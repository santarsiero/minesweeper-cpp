#include <SFML/Graphics.hpp>
#include "BelowBoard.h"
#include <iostream>
using namespace std;

BelowBoard::BelowBoard(int width, int height, int flags, int status, sf::RenderWindow& window2) : width(width), height(height), flags(flags), status(status), window2(window2){
    if (!digits_text.loadFromFile("files/images/digits.png")) {
        cout << "Error loading digits" << endl;
        exit(-1);
    }
}

sf::Sprite BelowBoard::Get_Digit(int num){
    sf::Sprite digits;
    digits.setTexture(digits_text);
    int dist = num*21;
    digits.setTextureRect(sf::IntRect(dist, 0, 21, 32));
    return digits;
}

void BelowBoard::Draw_Flags(int d1, int d2, int d3){
    sf::Sprite sd1 = Get_Digit(d1);
    sf::Sprite sd2 = Get_Digit(d2);
    sf::Sprite sd3 = Get_Digit(d3);
    float y = 32.0f * (height + 0.5f) + 16.0f;
    sd1.setPosition(33, y);
    sd2.setPosition(54, y);
    sd3.setPosition(75, y);
    window2.draw(sd1);
    window2.draw(sd2);
    window2.draw(sd3);
}


void BelowBoard::DrawCount(){
    sf::Sprite sd1;
    sf::Sprite sd2;
    sf::Sprite sd3;
    int disp_num = flags;

    if(disp_num < 0){
        sf::Sprite sdn = Get_Digit(10);
        float y = 32.0f * (height + 0.5f) + 16.0f;
        sdn.setPosition(12, y);
        window2.draw(sdn);
        disp_num*=-1;
    }
        if(disp_num >= 100){
            int d1 = disp_num / 100;
            disp_num = disp_num / 10;
            int d2 = disp_num / 10;
            int d3 = disp_num % 10;
            Draw_Flags(d1, d2, d3);
        }
        else if(disp_num >= 10){
            int d2 = disp_num / 10;
            int d3 = disp_num % 10;
            Draw_Flags(0, d2, d3);
        }
        else if(disp_num >= 1){
            Draw_Flags(0,0,disp_num);
        }
        else{
            Draw_Flags(0,0,0);
        }
    }

void BelowBoard::DrawStatus(){
    sf::Sprite face;
    sf::Texture face_text;
    if(status == -1){
        if(!face_text.loadFromFile("files/images/face_lose.png")){
            cout << "Error loading flag" << endl;
            exit(-1);
        }
    }
    else if(status == 1){
        if(!face_text.loadFromFile("files/images/face_win.png")){
            cout << "Error loading flag" << endl;
            exit(-1);
        }
    }
    else if(status == 0){
        if(!face_text.loadFromFile("files/images/face_happy.png")){
        cout << "Error loading flag" << endl;
        exit(-1);
        }
    }
    float x = width / 2.0f * 32.0f - 32.0f;
    float y = 32.0f * (height + 0.5f);
    face.setTexture(face_text);
    face.setPosition(x, y);
    window2.draw(face);

    // draw debug
    sf::Texture debug_text;
    if(!debug_text.loadFromFile("files/images/debug.png")){
        cout << "Error loading flag" << endl;
        exit(-1);
    }
    x = width * 32.0f - 304.0f;
    y = 32.0f * (height + 0.5f);
    sf::Sprite debug;
    debug.setTexture(debug_text);
    debug.setPosition(x, y);
    window2.draw(debug);

    // draw leaderboard
    sf::Texture leader_text;
    if(!leader_text.loadFromFile("files/images/leaderboard.png")){
        cout << "Error loading flag" << endl;
        exit(-1);
    }
    x = width * 32.0f - 176.0f;
    y = 32.0f * (height + 0.5f);
    sf::Sprite leader;
    leader.setTexture(leader_text);
    leader.setPosition(x, y);
    window2.draw(leader);
}

void BelowBoard::DrawTime(int time){
    int d1 = 0;
    int d2 = 0;
    int d3 = 0;
    int d4 = 0;
    if(time>=6000){
        d1 = 9;
        d2 = 9;
        d3 = 6;
    }
    else{
        if(time>=600){
            d1 = time/600;
            time-=600*d1;
        }
        if(time>=60){
            d2 = time/60;
            time-=60*d2;
        }
        if(time>=10){
            d3 = time/10;
            time%=10;
        }
        d4 = time;
    }
    sf::Sprite sd1 = Get_Digit(d1);
    sf::Sprite sd2 = Get_Digit(d2);
    sf::Sprite sd3 = Get_Digit(d3);
    sf::Sprite sd4 = Get_Digit(d4);
    float x = width * 32.0f - 97.0f;
    float y = 32.0f * (height + 0.5f) + 16.0f;
    sd1.setPosition(x, y);
    sd2.setPosition(x+21, y);
    sd3.setPosition(x+43, y);
    sd4.setPosition(x+64, y);
    window2.draw(sd1);
    window2.draw(sd2);
    window2.draw(sd3);
    window2.draw(sd4);
}

void BelowBoard::DrawPause(){
    sf::Sprite pause;
    sf::Texture pause_text;
    if(!pause_text.loadFromFile("files/images/pause.png")){
        cout << "Error loading flag" << endl;
        exit(-1);
    }
    pause.setTexture(pause_text);
    float x = width * 32.0f - 240.0f;
    float y = 32.0f * (height + 0.5f);
    pause.setPosition(x, y);
    window2.draw(pause);
}

void BelowBoard::DrawPlay(){
    sf::Sprite play;
    sf::Texture play_text;
    if(!play_text.loadFromFile("files/images/play.png")){
        cout << "Error loading flag" << endl;
        exit(-1);
    }
    play.setTexture(play_text);
    float x = width * 32.0f - 240.0f;
    float y = 32.0f * (height + 0.5f);
    play.setPosition(x, y);
    window2.draw(play);
}