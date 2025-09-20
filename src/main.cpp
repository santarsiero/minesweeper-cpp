#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include "Welcome.h"
#include "BelowBoard.h"
#include "Gameboard.h"
#include "Leaderboard.h"
using namespace std;

int main() {
    // this board is not full random, but that will be an easy fix in the get mines section

    ifstream file("files/config.cfg");
    if (!file.is_open()) {
        cout << "Error opening file" << endl;
        return -1;
    }
    int width, height, mines;
    file >> width >> height >> mines;
    file.close();

    // Create Welcome object
    Welcome welcomeScreen(width, height);

    // Create the SFML window
    sf::RenderWindow window1(sf::VideoMode(width * 32, (height * 32) + 100), "SFML window", sf::Style::Close);

    while (window1.isOpen()) {
        sf::Event event;
        while (window1.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window1.close();

            if (event.type == sf::Event::TextEntered) {
                char key = static_cast<char>(event.text.unicode);
                if( (key == 10)&&(welcomeScreen.empty_name())){
                    window1.close();
                }
                welcomeScreen.updateName(key);
            }
        }

        window1.clear(sf::Color::Blue);
        window1.draw(welcomeScreen.getText1());
        window1.draw(welcomeScreen.getText2());
        window1.draw(welcomeScreen.getText3());
        window1.display();
    }

// timer kinda works, but it is jerky, and need to add funtions so it stops when win or lose
// also there was a weird things where it did not start, but idk why
    sf::RenderWindow window2(sf::VideoMode(width * 32, (height * 32) + 100), "SFML window", sf::Style::Close);
    Gameboard Board(width, height, mines, mines, window2);
    Board.Set_Check_Agasinst();
    Board.Set_Master_Board();
    Board.Reset();
    int status = 0;
    bool debug = false;
    bool only_once = true;

    auto startTime = chrono::high_resolution_clock::now();
    int loopTime = 0;
    int total_loopTime = 0;

    while (window2.isOpen()){
        auto currentTime = chrono::high_resolution_clock::now();
        sf::Event event;
        window2.clear(sf::Color::White);
        Board.SetGameboard(debug);// this one draws the board

        while(window2.pollEvent(event)) {
            if(event.type == sf::Event::Closed) {
                window2.close();
            }
            if (event.type == sf::Event::MouseButtonPressed){
                sf::Vector2i click = sf::Mouse::getPosition(window2);
                if(click.x < width*32 && click.y < height*32){ // it might be <= idrk
                    if (event.mouseButton.button == sf::Mouse::Right){
                        Board.Set_Flags(click);
                    }
                    else if (event.mouseButton.button == sf::Mouse::Left){
                        Board.Set_Click(click);
                    }
                }
                else{



                    //debug clicked
                    if (click.x >= width * 32.0f - 304.0f && click.x < width * 32.0f - 240.0f && (click.y >=
                        32.0f * (height + 0.5f) && click.y < 32.0f * (height + 0.5f) + 64.0f) && status == 0){
                        if(debug){
                            debug = false;
                        }
                        else{
                            debug = true;
                        }
                    }






                    bool ppc = false;
                    bool paused = true;
                    //paused clicked
                    if (click.x >= width * 32.0f - 240.0f && click.x < width * 32.0f - 176.0f &&
                        click.y >= 32.0f * (height + 0.5f) && click.y < 32.0f * (height + 0.5f) + 64.0f && status == 0){

                        auto seconds = chrono::duration_cast<chrono::seconds>(currentTime - startTime);
                        auto loopStart = chrono::high_resolution_clock::now();
                        int stopped = seconds.count() - total_loopTime;

                        sf::Event eventp1;
                        while (paused) {
                            if(event.type == sf::Event::Closed) {
                            window2.close();
                        }
                            while (window2.pollEvent(eventp1)) {


                                auto loopEnd = chrono::high_resolution_clock::now();
                                loopTime = chrono::duration_cast<chrono::seconds>(loopEnd - loopStart).count();

                                window2.clear(sf::Color::White);
                                Board.Pasued_Board();
                                int flags = Board.Get_Flags();
                                status = Board.Get_Status();
                                BelowBoard below(width, height, flags, status, window2);
                                below.DrawCount();
                                below.DrawStatus();
                                below.DrawTime(stopped);
                                below.DrawPlay();
                                window2.display();
                                if (eventp1.type == sf::Event::MouseButtonPressed && eventp1.mouseButton.button == sf::Mouse::Left) {
                                    sf::Vector2i p_click = sf::Mouse::getPosition(window2);
                                    //play clicked
                                    if (p_click.x >= width * 32.0f - 240.0f && p_click.x < width * 32.0f - 176.0f &&
                                        p_click.y >= 32.0f * (height + 0.5f) && p_click.y < 32.0f * (height + 0.5f) + 64.0f && status == 0) {
                                        paused = false;
                                        }
                                    //restart clicked
                                    if (p_click.x >= width / 2.0f * 32.0f - 32.0f && p_click.x < width / 2.0f * 32.0f + 32.0f &&
                                        p_click.y >= 32.0f * (height + 0.5f) && p_click.y < 32.0f * (height + 0.5f) + 64.0f) {
                                        paused = false;
                                        ppc = true;
                                        }


                                    //need to add leaderboard function

                                    if (p_click.x >= width * 32.0f - 176.0f && p_click.x < width * 32.0f - 112.0f &&
                                        p_click.y >= 32.0f * (height + 0.5f) && p_click.y < 32.0f * (height + 0.5f) + 64.0f && status == 0){
                                        int Lflags = Board.Get_Flags();
                                        window2.close();

                                        // Open window3
                                        bool leadered = true;
                                        sf::RenderWindow window6(sf::VideoMode(width * 32, (height * 32) + 100), "SFML window", sf::Style::Close);
                                        sf::RenderWindow window5(sf::VideoMode(width * 16, (height * 16) + 50), "Leaderboard", sf::Style::Close);
                                        Leaderboard leaderboard(width, height, window5);


                                        while (leadered && window5.isOpen() && window6.isOpen()) {
                                            sf::Event eventl1;
                                            while (window5.pollEvent(eventl1)) {


                                                if (eventl1.type == sf::Event::Closed) {
                                                    leadered = false;
                                                    window5.close();
                                                    window6.close();
                                                }
                                            }
                                            window6.clear(sf::Color::White);
                                            Gameboard Lboard(width, height, mines, mines, window6);
                                            Lboard.Pasued_Board();
                                            status = Board.Get_Status();
                                            BelowBoard below(width, height, Lflags, 0, window6);
                                            below.DrawCount();
                                            below.DrawStatus();
                                            below.DrawTime(stopped);
                                            below.DrawPlay();
                                            window6.display();

                                            window5.clear(sf::Color::Blue);
                                            leaderboard.Get_Leaderboard(false);
                                            window5.display();


                                        }

                                        if (!window2.isOpen()) {
                                            window2.create(sf::VideoMode(width * 32, (height * 32) + 100), "SFML window", sf::Style::Close);
                                        }
                                    }


                                }
                            }
                        }
                        total_loopTime += loopTime;
                    }






                    //leaderboard clicked.     not working
                    if (click.x >= width * 32.0f - 176.0f && click.x < width * 32.0f - 112.0f &&
                        click.y >= 32.0f * (height + 0.5f) && click.y < 32.0f * (height + 0.5f) + 64.0f && status == 0)
                    {
                        auto seconds = chrono::duration_cast<chrono::seconds>(currentTime - startTime);
                        auto loopStart = chrono::high_resolution_clock::now();
                        int stopped = seconds.count() - total_loopTime;
                        int Lflags = Board.Get_Flags();
                        window2.close();

                        // Open window3
                        bool leadered = true;
                        sf::RenderWindow window4(sf::VideoMode(width * 32, (height * 32) + 100), "SFML window", sf::Style::Close);
                        sf::RenderWindow window3(sf::VideoMode(width * 16, (height * 16) + 50), "Leaderboard", sf::Style::Close);
                        Leaderboard leaderboard(width, height, window3);


                        while (leadered && window3.isOpen() && window4.isOpen()) {
                            sf::Event eventl1;
                            while (window3.pollEvent(eventl1)) {

                                auto loopEnd = chrono::high_resolution_clock::now();
                                loopTime = chrono::duration_cast<chrono::seconds>(loopEnd - loopStart).count();

                                if (eventl1.type == sf::Event::Closed) {
                                    leadered = false;
                                    window3.close();
                                    window4.close();
                                }
                            }
                            window4.clear(sf::Color::White);
                            Gameboard Lboard(width, height, mines, mines, window4);
                            Lboard.Pasued_Board();
                            status = Board.Get_Status();
                            BelowBoard below(width, height, Lflags, 0, window4);
                            below.DrawCount();
                            below.DrawStatus();
                            below.DrawTime(stopped);
                            below.DrawPlay();
                            window4.display();


                            window3.clear(sf::Color::Blue);
                            leaderboard.Get_Leaderboard(false);
                            window3.display();


                        }

                        if (!window2.isOpen()) {
                            window2.create(sf::VideoMode(width * 32, (height * 32) + 100), "SFML window", sf::Style::Close);
                        }
                        total_loopTime += loopTime;
                    }





                    //restart clicked
                    if (click.x >= width / 2.0f * 32.0f - 32.0f && click.x < width / 2.0f * 32.0f + 32.0f && (click.y >=
                        32.0f * (height + 0.5f) && click.y < 32.0f * (height + 0.5f) + 64.0f) || ppc){
                        Board.Reset();
                        startTime = chrono::high_resolution_clock::now();
                        debug = false;
                        only_once = true;
                        total_loopTime = 0;
                        }

                }
                //add else if for if pause, debug, or leaderboard, status is set to 0, so only work if 0

            }
        }
        int flags = Board.Get_Flags();
        status = Board.Get_Status();
        if(status == 1){
            debug = false;
        }
        BelowBoard below(width, height, flags, status, window2);
        below.DrawCount();
        below.DrawStatus();
        below.DrawPause();


        //cout << "I promise IM in the game" << endl;


        int seconds = chrono::duration_cast<chrono::seconds>(currentTime - startTime).count() - total_loopTime;
        below.DrawTime(seconds);
        // pauses timer for when game is won or lost
        if(status!=0){
            sf::Event eventp2;
            bool in_loop = true;
            while(in_loop){
                if(event.type == sf::Event::Closed) {
                    window2.close();
                }
                while (window2.pollEvent(eventp2)){
                    window2.clear(sf::Color::White);
                    Board.SetGameboard(debug);

                    int flags = Board.Get_Flags();
                    status = Board.Get_Status();
                    BelowBoard below(width, height, flags, status, window2);
                    below.DrawCount();
                    below.DrawStatus();
                    below.DrawTime(seconds);
                    below.DrawPause();
                    window2.display();

//maybe add leaderboard win here

                    if(status==1 && only_once){
                        int Lflags = Board.Get_Flags();
                                        status = Board.Get_Status();
                                        vector<vector<int>> mtemp = Board.Get_Master_Board();
                                        vector<vector<int>> ctemp = Board.Get_Post_Against();
                                        window2.close();

                                        // Open window3
                                        bool leadered = true;
                                        sf::RenderWindow window12(sf::VideoMode(width * 32, (height * 32) + 100), "SFML window", sf::Style::Close);
                                        sf::RenderWindow window11(sf::VideoMode(width * 16, (height * 16) + 50), "Leaderboard", sf::Style::Close);
                                        Leaderboard leaderboard(width, height, window11);
                                        leaderboard.Set_Array(seconds, welcomeScreen.getName());

                                        while (leadered && window11.isOpen() && window12.isOpen()) {
                                            sf::Event eventl1;
                                            while (window11.pollEvent(eventl1)) {
                                                if (eventl1.type == sf::Event::Closed) {
                                                    leadered = false;
                                                    window11.close();
                                                    window12.close();
                                                }
                                            }
                                            window12.clear(sf::Color::White);
                                            Gameboard Lboard(width, height, mines, mines, window12);
                                            Lboard.Set_Post(ctemp, mtemp);
                                            Lboard.SetGameboard(false);
                                            BelowBoard below(width, height, Lflags, status, window12);
                                            below.DrawCount();
                                            below.DrawStatus();
                                            below.DrawTime(seconds); // idk if this is right
                                            below.DrawPause();
                                            window12.display();

                                            window11.clear(sf::Color::Blue);
                                            leaderboard.Get_Leaderboard(true);
                                            window11.display();
                                        }

                                        if (!window2.isOpen()) {
                                            window2.create(sf::VideoMode(width * 32, (height * 32) + 100), "SFML window", sf::Style::Close);
                                        }
                        only_once = false;
                    }



                    if (eventp2.type == sf::Event::MouseButtonPressed && eventp2.mouseButton.button == sf::Mouse::Left)
                    {
                        sf::Vector2i p_click = sf::Mouse::getPosition(window2);
                        if (p_click.x >= width / 2.0f * 32.0f - 32.0f && p_click.x < width / 2.0f * 32.0f + 32.0f &&
                                        p_click.y >= 32.0f * (height + 0.5f) && p_click.y < 32.0f * (height + 0.5f) + 64.0f) {
                            in_loop = false;
                                        }
                        //need to add leaderboard function
                        if (p_click.x >= width * 32.0f - 176.0f && p_click.x < width * 32.0f - 112.0f && p_click.y >= 32.0f * (height + 0.5f) &&
                            p_click.y < 32.0f * (height + 0.5f) + 64.0f){
                                        int Lflags = Board.Get_Flags();
                                        status = Board.Get_Status();
                                        vector<vector<int>> mtemp = Board.Get_Master_Board();
                                        vector<vector<int>> ctemp = Board.Get_Post_Against();
                                        window2.close();

                                        // Open window3
                                        bool leadered = true;
                                        sf::RenderWindow window12(sf::VideoMode(width * 32, (height * 32) + 100), "SFML window", sf::Style::Close);
                                        sf::RenderWindow window11(sf::VideoMode(width * 16, (height * 16) + 50), "Leaderboard", sf::Style::Close);
                                        Leaderboard leaderboard(width, height, window11);


                                        while (leadered && window11.isOpen() && window12.isOpen()) {
                                            sf::Event eventl1;
                                            while (window11.pollEvent(eventl1)) {
                                                if (eventl1.type == sf::Event::Closed) {
                                                    leadered = false;
                                                    window11.close();
                                                    window12.close();
                                                }
                                            }
                                            window12.clear(sf::Color::White);
                                            Gameboard Lboard(width, height, mines, mines, window12);
                                            Lboard.Set_Post(ctemp, mtemp);
                                            Lboard.SetGameboard(false);
                                            BelowBoard below(width, height, Lflags, status, window12);
                                            below.DrawCount();
                                            below.DrawStatus();
                                            below.DrawTime(seconds); // idk if this is right
                                            below.DrawPause();
                                            window12.display();

                                            window11.clear(sf::Color::Blue);
                                            if (status == 1){
                                                leaderboard.Get_Leaderboard(true);
                                            }else{
                                                leaderboard.Get_Leaderboard(false);

                                            }
                                            window11.display();
                                        }

                                        if (!window2.isOpen()) {
                                            window2.create(sf::VideoMode(width * 32, (height * 32) + 100), "SFML window", sf::Style::Close);
                                        }
                                    }
                    }
                }
            }
            Board.Reset();
            startTime = chrono::high_resolution_clock::now();
            debug = false;
            only_once = true;
            total_loopTime = 0;
        }


        window2.display();
    }





    return 0;
}
