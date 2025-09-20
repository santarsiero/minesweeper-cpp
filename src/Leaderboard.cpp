#include "Leaderboard.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;


//not wewwriting the leaderboard


void Leaderboard::setText(sf::Text &text, float x, float y) {
    sf::FloatRect textRect = text.getLocalBounds();
    text.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
    text.setPosition(sf::Vector2f(x, y));
}

Leaderboard::Leaderboard(int width, int height,  sf::RenderWindow &window3) : width(width), height(height), window3(window3){
    if (!font.loadFromFile("files/font.ttf")) {
        cout << "Error loading font" << endl;
        exit(-1);
    }
    postion = 0;
    updated = false;
}

void Leaderboard::Get_Leaderboard(bool win){
    sf::Text text1;
    text1.setFont(font);
    text1.setCharacterSize(20);
    text1.setFillColor(sf::Color::White);
    text1.setStyle(sf::Text::Bold | sf::Text::Underlined);
    text1.setString("LEADERBOARD");
    setText(text1, width * 16 / 2, (height * 16 + 50)/ 2 - 120);
    window3.draw(text1);

    string stats = {};
    ifstream file("files/leaderboard.txt");

    if (!file.is_open()) {
        cout << "Error: Could not open the file " << endl;
        exit(-1);
    }

    string line;
    int number = 1;
    while (getline(file, line)) {
        stringstream ss(line);
        string time;
        string name;
        getline(ss, time, ',');
        getline(ss, name, ',');
        if(win && number == postion+1 && updated){
            stats += to_string(number) + ".\t" + time + "\t " + name + "*" + "\n\n";
        }
        else{
            stats += to_string(number) + ".\t" + time + "\t " + name + "\n\n";
        }
        number++;
    }
    file.close();

    sf::Text text2;
    text2.setFont(font);
    text2.setCharacterSize(18);
    text2.setFillColor(sf::Color::White);
    text2.setStyle(sf::Text::Bold);
    text2.setString(stats);
    setText(text2, width * 16 / 2, (height * 16 + 50)/ 2 + 20);
    window3.draw(text2);
}


void Leaderboard::ReWrite(){
    ofstream file("files/leaderboard.txt", ios::out | ios::trunc);
    if (!file.is_open()) {
        cout << "Error: Unable to open the file." << endl;
        exit(-1);
    }
    for(int i = 0; i<5; i++){
        string temp = names[i][0] + "," + names[i][1];
        file << temp << endl;
    }
    file.close();
    updated = true;
}


void Leaderboard::Set_Array(int time, string name)
{
    ifstream file("files/leaderboard.txt");

    if (!file.is_open()) {
        cout << "Error: Could not open the file " << endl;
        exit(-1);
    }

    string line;
    int number = 0;
    while (getline(file, line)) {
        stringstream ss(line);
        string time_l;
        string name_l;
        getline(ss, time_l, ',');
        getline(ss, name_l, ',');
        names[number][0] = time_l;
        names[number][1] = name_l;
        number++;
    }
    file.close();

    int d1 = 0;
    int d2 = 0;
    int d3 = 0;
    int d4 = 0;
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

    int min = d1*10 + d2;
    int sec = d3*10 + d4;
    int index = 5;

    for(int i = 0; i < 5; i++){

        string min_sub = names[i][0].substr(0, 2);
        string sec_sub = names[i][0].substr(3, 2);

        int comp_min = stoi(min_sub);
        int comp_sec = stoi(sec_sub);

        if((min == comp_min && sec < comp_sec) || min < comp_min){
            index = i;
            break;
        }
    }
    if(index == 5){
        updated = false;
        return;
    }
    string f_time = "";
    if(d1 == 0 && d3 != 0){
        f_time = "0" + to_string(min) + ":" + to_string(sec);
    }
    else if(d1 != 0 && d3 == 0){
        f_time = to_string(min) + ":" + "0" + to_string(sec);
    }
    else if(d1 == 0 && d3 == 0){
        f_time = "0" + to_string(min) + ":" + "0" + to_string(sec);
    }
    else{
        f_time = to_string(min) + ":" + to_string(sec);
    }
    if(index == 0){
        names[4][0] = names[3][0];
        names[4][1] = names[3][1];
        names[3][0] = names[2][0];
        names[3][1] = names[2][1];
        names[2][0] = names[1][0];
        names[2][1] = names[1][1];
        names[1][0] = names[0][0];
        names[1][1] = names[0][1];
    }
    if(index == 1){
        names[4][0] = names[3][0];
        names[4][1] = names[3][1];
        names[3][0] = names[2][0];
        names[3][1] = names[2][1];
        names[2][0] = names[1][0];
        names[2][1] = names[1][1];
    }
    if(index == 2){
        names[4][0] = names[3][0];
        names[4][1] = names[3][1];
        names[3][0] = names[2][0];
        names[3][1] = names[2][1];
    }
    if(index == 3){
        names[4][0] = names[3][0];
        names[4][1] = names[3][1];
    }
    names[index][0] = f_time;
    names[index][1] = name;
    postion = index;
    ReWrite();

}








