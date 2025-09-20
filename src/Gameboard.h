#include <SFML/Graphics.hpp>
#include "Check.h"
using namespace std;


#ifndef GAMEBOARD_H
#define GAMEBOARD_H



class Gameboard {
    public:
        Gameboard(int width, int height, int mines, int flags, sf::RenderWindow &window2);
        void SetGameboard(bool debug);
        vector<sf::Vector2i> GetMines();
        void Set_Check_Agasinst();
        void Set_Master_Board();
        vector<vector<int>> Get_Check_Agasinst();
        vector<vector<int>> Get_Master_Board();
        void Set_Flags(sf::Vector2i &pos);
        int Get_Flags();
        void Check_Zeros(int x, int y);
        void Set_Click(sf::Vector2i& pos);
        int Get_Status();
        void Reset();
        void Pasued_Board();
        void Set_Post(vector<vector<int>> &checked, vector<vector<int>>& mastered);
        vector<vector<int>> Get_Post_Against();
        vector<vector<int>> Get_Post_Master();


    private:
        int width;
        int height;
        int mines;
        int flags;
        int status;
        sf::RenderWindow &window2;
        vector<vector<int>> check_against;
        vector<vector<int>> master;

};



#endif //GAMEBOARD_H
