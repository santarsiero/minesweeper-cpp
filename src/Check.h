#include <SFML/Graphics.hpp>
#include <vector>
#ifndef CHECK_H
#define CHECK_H
using namespace std;

class Check {
public:
    int tile_click(int x, int y);
    Check(vector<sf::Vector2i> &mine_vec, int &width, int &height);

private:
    bool is_mine(vector<sf::Vector2i> &mine_vec, int x, int y);
    vector<sf::Vector2i> &mine_vec;
    int x;
    int y;
    int height;
    int width;
};



#endif
