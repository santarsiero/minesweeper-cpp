#include <SFML/Graphics.hpp>
using namespace std;
// Created by Nick Santarsiero on 11/15/24.
//

#ifndef BELOWBOARD_H
#define BELOWBOARD_H



class BelowBoard {
    public:
        BelowBoard(int width, int height, int flags, int status, sf::RenderWindow &window2);
        void DrawTimer();
        void DrawStatus(); // includes drawing he debug button and leaderboard
        void DrawCount();
        void DrawTime(int time);
        void DrawPause();
        void DrawPlay();




    private:
        int width;
        int height;
        int flags;
        int status;
        sf::RenderWindow &window2;
        sf::Sprite Get_Digit(int num);
        void Draw_Flags(int d1, int d2, int d3);
        sf::Texture digits_text;
};



#endif //BELOWBOARD_H
