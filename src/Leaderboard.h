#include <SFML/Graphics.hpp>
#include <string>
#ifndef LEADERBOARD_H
#define LEADERBOARD_H
using namespace std;

class Leaderboard {
    public:
      Leaderboard(int width, int height, sf::RenderWindow &window3);
      void Set_Leaderboard(int time, string name); //prob need a get name function in Welcome
      void Get_Leaderboard(bool win);
      void Set_Array(int time, string name);

    private:
      int width;
      int height;
      sf::Font font;
      sf::RenderWindow &window3;
      void setText(sf::Text &text, float x, float y);
      string names[5][2];
      int times[5];
      int postion;
      void ReWrite();
      bool updated;
};



#endif