#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <vector>
#include <ctime>
#include "Check.h"
using namespace std;


           bool Check::is_mine(vector<sf::Vector2i> &mine_vec, int x, int y){
            for(int i = 0; i < mine_vec.size(); i++){
                if(x == mine_vec[i].x && y == mine_vec[i].y){
                    return true;
                }
            }
            return false;
        }


    Check::Check(vector<sf::Vector2i> &mine_vec, int &width, int &height) : mine_vec(mine_vec), width(width), height(height){}


        int Check::tile_click(int x, int y){
          if(x == 0 && y == 0){
            int count = 0;
            if(is_mine(mine_vec, 0, 0)){
                return -1;
            }
            else{
                if(is_mine(mine_vec, 0, 1)){
                    count++;
                }
                if(is_mine(mine_vec, 1, 1)){
                    count++;
                }
                if(is_mine(mine_vec, 1, 0)){
                    count++;
                }
                return count;
            }
        }
        else if(x == width-1 && y == 0){
            int count = 0;
            if(is_mine(mine_vec, width-1, 0)){
                return -1;
            }
            else{
                if(is_mine(mine_vec, width-2, 0)){
                    count++;
                }
                if(is_mine(mine_vec, width-1, 1)){
                    count++;
                }
                if(is_mine(mine_vec, width-2, 1)){
                    count++;
                }
                return count;
            }
        }
        else if(x == 0 && y == height-1){
            int count = 0;
            if(is_mine(mine_vec, 0, height-1)){
                return -1;
            }
            else{
                if(is_mine(mine_vec, 1, height-1)){
                    count++;
                }
                if(is_mine(mine_vec, 1, height-2)){
                    count++;
                }
                if(is_mine(mine_vec, 0, height-2)){
                    count++;
                }
                return count;
            }
        }
        else if(x == width-1 && y == height-1){
            int count = 0;
            if(is_mine(mine_vec, width-1, height-1)){
                return -1;
            }
            else{
                if(is_mine(mine_vec, width-1, height-2)){
                    count++;
                }
                if(is_mine(mine_vec, width-2, height-2)){
                    count++;
                }
                if(is_mine(mine_vec, width-2, height-1)){
                    count++;
                }
                return count;
            }
        }

        // check sides
        else if(x == 0){
            int count = 0;
            if(is_mine(mine_vec, 0, y)){
                return -1;
            }
            else{
                if(is_mine(mine_vec, 0, y-1)){
                    count++;
                }
                if(is_mine(mine_vec, 1, y-1)){
                    count++;
                }
                if(is_mine(mine_vec, 1, y)){
                    count++;
                }
                if(is_mine(mine_vec, 1, y+1)){
                    count++;
                }
                if(is_mine(mine_vec, 0, y+1)){
                    count++;
                }
                return count;
            }
        }
        else if(x == width-1){
            int count = 0;
            if(is_mine(mine_vec, width-1, y)){
                return -1;
            }
            else{
                if(is_mine(mine_vec, width-1, y-1)){
                    count++;
                }
                if(is_mine(mine_vec, width-2, y-1)){
                    count++;
                }
                if(is_mine(mine_vec, width-2, y)){
                    count++;
                }
                if(is_mine(mine_vec, width-2, y+1)){
                    count++;
                }
                if(is_mine(mine_vec, width-1, y+1)){
                    count++;
                }
                return count;
            }
        }
        else if(y == 0){
            int count = 0;
            if(is_mine(mine_vec, x, 0)){
                return -1;
            }
            else{
                if(is_mine(mine_vec, x-1, 0)){
                    count++;
                }
                if(is_mine(mine_vec, x-1, 1)){
                    count++;
                }
                if(is_mine(mine_vec, x, 1)){
                    count++;
                }
                if(is_mine(mine_vec, x+1, 1)){
                    count++;
                }
                if(is_mine(mine_vec, x+1, 0)){
                    count++;
                }
                return count;
            }
        }
        else if(y == height-1){
            int count = 0;
            if(is_mine(mine_vec, x, height-1)){
                return -1;
            }
            else{
                if(is_mine(mine_vec, x-1, height-1)){
                    count++;
                }
                if(is_mine(mine_vec, x-1, height-2)){
                    count++;
                }
                if(is_mine(mine_vec, x, height-2)){
                    count++;
                }
                if(is_mine(mine_vec, x+1, height-2)){
                    count++;
                }
                if(is_mine(mine_vec, x+1, height-1)){
                    count++;
                }
                return count;
            }
        }
        // rest of board
        else{
          int count = 0;
            if(is_mine(mine_vec, x, y)){
                return -1;
            }
            else{
                if(is_mine(mine_vec, x-1, y-1)){
                    count++;
                }
                if(is_mine(mine_vec, x, y-1)){
                    count++;
                }
                if(is_mine(mine_vec, x+1, y-1)){
                    count++;
                }
                if(is_mine(mine_vec, x+1, y)){
                    count++;
                }
                if(is_mine(mine_vec, x+1, y+1)){
                    count++;
                }
                if(is_mine(mine_vec, x, y+1)){
                    count++;
                }
                if(is_mine(mine_vec, x-1, y+1)){
                    count++;
                }
                if(is_mine(mine_vec, x-1, y)){
                    count++;
                }
                return count;
            }
        }
    }
