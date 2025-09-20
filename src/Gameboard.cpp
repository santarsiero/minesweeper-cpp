#include <SFML/Graphics.hpp>
#include <iostream>
using namespace std;
#include "Check.h"
#include "Gameboard.h"
#include <random>
#include <algorithm>

Gameboard::Gameboard(int width, int height, int mines, int flags, sf::RenderWindow &window2) : width(width), height(height), mines(mines), flags(mines), window2(window2) {}

//0 = unclicked, 1 = clicked, 2 = flag


vector<sf::Vector2i> Gameboard::GetMines() {
    vector<sf::Vector2i> all_positions;
    vector<sf::Vector2i> mine_vec;
    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            all_positions.push_back(sf::Vector2i(x, y));
        }
    }
    random_device rd;
    mt19937 rng(rd());

    std::shuffle(all_positions.begin(), all_positions.end(), rng);

    mine_vec.assign(all_positions.begin(), all_positions.begin() + mines);

    return mine_vec;
}


void Gameboard::Set_Check_Agasinst(){
    // 0 = unclicked, 1 = clicked, 2 = flag

    for(int i = 0; i < width; i++){
        vector<int> temp;
        for(int j = 0; j < height; j++){
            temp.push_back(0);
        }
        check_against.push_back(temp);
    }
}



vector<vector<int>> Gameboard::Get_Check_Agasinst(){
   return check_against;
}



void Gameboard::Set_Master_Board(){
    vector<sf::Vector2i> mine_vec = GetMines();
    Check check(mine_vec, width, height);
    for(int i = 0; i < width; i++){
        vector<int> temp;
        for(int j = 0; j < height; j++){
            temp.push_back(check.tile_click(i, j));
        }
        master.push_back(temp);
    }
}



vector<vector<int>> Gameboard::Get_Master_Board(){
    return master;
}



//this might not be centered idrk

// 1 means tile reaveled, 0 meanas no flag, 2 means flag
void Gameboard::Set_Flags(sf::Vector2i& pos){
    if(status==0){
        int x = pos.x / 32;
        int y = pos.y / 32;

        if(check_against[x][y] == 1){
            return;
        }
        if(check_against[x][y] == 0){
            check_against[x][y] = 2;
            flags--;
        }
        else if(check_against[x][y] == 2){
            check_against[x][y] = 0;
            flags++;
        }
    }
}


int Gameboard::Get_Flags(){
    return flags;
}


void Gameboard::Check_Zeros(int x, int y){
        if(x == 0 && y == 0){
            if(master[0][1]>-1 && check_against[0][1] == 0){
                check_against[0][1] = 1;
                if(master[0][1]==0){
                    Check_Zeros(0, 1);
                }
            }
            if(master[1][1]>-1 && check_against[1][1] == 0){
                check_against[1][1] = 1;
                if(master[1][1]==0){
                    Check_Zeros(1, 1);
                }
            }
            if(master[1][0]>-1 && check_against[1][0] == 0){
                check_against[1][0] = 1;
                if(master[1][0]==0){
                    Check_Zeros(1, 0);
                }
            }
        }

        if(x == 24 && y == 0){
            if(master[23][0]>-1 && check_against[23][0] == 0){
                check_against[23][0] = 1;
                if(master[23][0]==0){
                    Check_Zeros(23, 0);
                }
            }
            if(master[24][1]>-1 && check_against[24][1] == 0){
                check_against[24][1] = 1;
                if(master[24][1]==0){
                    Check_Zeros(24, 1);
                }
            }
            if(master[23][1]>-1 && check_against[23][1] == 0){
                check_against[23][1] = 1;
                if(master[23][1]==0){
                    Check_Zeros(23, 1);
                }
            }
        }
        else if(x == 0 && y == 15){
            if(master[1][15]>-1 && check_against[1][15] == 0){
                check_against[1][15] = 1;
                if(master[1][15]==0){
                    Check_Zeros(1, 15);
                }
            }
            if(master[1][14]>-1 && check_against[1][14] == 0){
                check_against[1][14] = 1;
                if(master[1][14]==0){
                    Check_Zeros(1, 14);
                }
            }
            if(master[0][14]>-1 && check_against[0][14] == 0){
                check_against[0][14] = 1;
                if(master[0][14]==0){
                    Check_Zeros(0, 14);
                }
            }
        }
        else if(x == 24 && y == 15){
            if(master[24][14]>-1 && check_against[24][14] == 0){
                check_against[24][14] = 1;
                if(master[24][14]==0){
                    Check_Zeros(24, 14);
                }
            }
            if(master[23][14]>-1 && check_against[23][14] == 0){
                check_against[23][14] = 1;
                if(master[23][14]==0){
                    Check_Zeros(23, 14);
                }
            }
            if(master[23][15]>-1 && check_against[23][15] == 0){
                check_against[23][15] = 1;
                if(master[23][15]==0){
                    Check_Zeros(23, 15);
                }
            }
        }
        // check sides   0, y-1
        else if(x == 0){
            if(master[0][y-1]>-1 && check_against[0][y-1] == 0){
                check_against[0][y-1] = 1;
                if(master[0][y-1]==0){
                    Check_Zeros(0, y-1);
                }
            }
            if(master[1][y-1]>-1 && check_against[1][y-1] == 0){
                check_against[1][y-1] = 1;
                if(master[1][y-1]==0){
                    Check_Zeros(1, y-1);
                }
            }
            if(master[1][y]>-1 && check_against[1][y] == 0){
                check_against[1][y] = 1;
                if(master[1][y]==0){
                    Check_Zeros(1, y);
                }
            }
            if(master[1][y+1]>-1 && check_against[1][y+1] == 0){
                check_against[1][y+1] = 1;
                if(master[1][y+1]==0){
                    Check_Zeros(1, y+1);
                }
            }
            if(master[0][y+1]>-1 && check_against[0][y+1] == 0){
                check_against[0][y+1] = 1;
                if(master[0][y+1]==0){
                    Check_Zeros(0, y+1);
                }
            }
        }
        else if(x == 24){
            if(master[24][y-1]>-1 && check_against[24][y-1] == 0){
                check_against[24][y-1] = 1;
                if(master[24][y-1]==0){
                    Check_Zeros(24, y-1);
                }
            }
            if(master[23][y-1]>-1 && check_against[23][y-1] == 0){
                check_against[23][y-1] = 1;
                if(master[23][y-1]==0){
                    Check_Zeros(23, y-1);
                }
            }
            if(master[23][y]>-1 && check_against[23][y] == 0){
                check_against[23][y] = 1;
                if(master[23][y]==0){
                    Check_Zeros(23, y);
                }
            }
            if(master[23][y+1]>-1 && check_against[23][y+1] == 0){
                check_against[23][y+1] = 1;
                if(master[23][y+1]==0){
                    Check_Zeros(23, y+1);
                }
            }
            if(master[24][y+1]>-1 && check_against[24][y+1] == 0){
                check_against[24][y+1] = 1;
                if(master[24][y+1]==0){
                    Check_Zeros(24, y+1);
                }
            }
        }
        else if(y == 0){
            if(master[x-1][0]>-1 && check_against[x-1][0] == 0){
                check_against[x-1][0] = 1;
                if(master[x-1][0]==0){
                    Check_Zeros(x-1, 0);
                }
            }
            if(master[x-1][1]>-1 && check_against[x-1][1] == 0){
                check_against[x-1][1] = 1;
                if(master[x-1][1]==0){
                    Check_Zeros(x-1, 1);
                }
            }
            if(master[x][1]>-1 && check_against[x][1] == 0){
                check_against[x][1] = 1;
                if(master[x][1]==0){
                    Check_Zeros(x, 1);
                }
            }
            if(master[x+1][1]>-1 && check_against[x+1][1] == 0){
                check_against[x+1][1] = 1;
                if(master[x+1][1]==0){
                    Check_Zeros(x+1, 1);
                }
            }
            if(master[x+1][0]>-1 && check_against[x+1][0] == 0){
                check_against[x+1][0] = 1;
                if(master[x+1][0]==0){
                    Check_Zeros(x+1, 0);
                }
            }
        }
        else if(y == 15){
            if(master[x-1][15]>-1 && check_against[x-1][15] == 0){
                check_against[x-1][15] = 1;
                if(master[x-1][15]==0){
                    Check_Zeros(x-1, 15);
                }
            }
            if(master[x-1][14]>-1 && check_against[x-1][14] == 0){
                check_against[x-1][14] = 1;
                if(master[x-1][14]==0){
                    Check_Zeros(x-1, 14);
                }
            }
            if(master[x][14]>-1 && check_against[x][14] == 0){
                check_against[x][14] = 1;
                if(master[x][14]==0){
                    Check_Zeros(x, 14);
                }
            }
            if(master[x+1][14]>-1 && check_against[x+1][14] == 0){
                check_against[x+1][14] = 1;
                if(master[x+1][14]==0){
                    Check_Zeros(x+1, 14);
                }
            }
            if(master[x+1][15]>-1 && check_against[x+1][15] == 0){
                check_against[x+1][15] = 1;
                if(master[x+1][15]==0){
                    Check_Zeros(x+1, 15);
                }
            }
        }
        // rest of board
        else{
            if(master[x-1][y-1]>-1 && check_against[x-1][y-1] == 0){
                check_against[x-1][y-1] = 1;
                if(master[x-1][y-1]==0){
                    Check_Zeros(x-1, y-1);
                }
            }
            if(master[x][y-1]>-1 && check_against[x][y-1] == 0){
                check_against[x][y-1] = 1;
                if(master[x][y-1]==0){
                    Check_Zeros(x, y-1);
                }
            }
            if(master[x+1][y-1]>-1 && check_against[x+1][y-1] == 0){
                check_against[x+1][y-1] = 1;
                if(master[x+1][y-1]==0){
                    Check_Zeros(x+1, y-1);
                }
            }
            if(master[x+1][y]>-1 && check_against[x+1][y] == 0){
                check_against[x+1][y] = 1;
                if(master[x+1][y]==0){
                    Check_Zeros(x+1, y);
                }
            }
            if(master[x+1][y+1]>-1 && check_against[x+1][y+1] == 0){
                check_against[x+1][y+1] = 1;
                if(master[x+1][y+1]==0){
                    Check_Zeros(x+1, y+1);
                }
            }
            if(master[x][y+1]>-1 && check_against[x][y+1] == 0){
                check_against[x][y+1] = 1;
                if(master[x][y+1]==0){
                    Check_Zeros(x, y+1);
                }
            }
            if(master[x-1][y+1]>-1 && check_against[x-1][y+1] == 0){
                check_against[x-1][y+1] = 1;
                if(master[x-1][y+1]==0){
                    Check_Zeros(x-1, y+1);
                }
            }
            if(master[x-1][y]>-1 && check_against[x-1][y] == 0){
                check_against[x-1][y] = 1;
                if(master[x-1][y]==0){
                    Check_Zeros(x-1, y);
                }
            }
        }

}


void Gameboard::Set_Click(sf::Vector2i& pos){
    if (status == 0){
        int x = pos.x / 32;
        int y = pos.y / 32;
        if(check_against[x][y] == 1 || check_against[x][y] == 2){
            return;
        }
        if(check_against[x][y] == 0){
            check_against[x][y] = 1;
            if(master[x][y] == 0){
                Check_Zeros(x, y);
            }
        }
    }
}



void Gameboard::SetGameboard(bool debug){
    int x = 0;
    sf::Texture untile_text;
    if (!untile_text.loadFromFile("files/images/tile_hidden.png")) {
        cout << "Error loading tile" << endl;
        exit(-1);
    }
    sf::Sprite untile;
    untile.setTexture(untile_text);


    sf::Texture flag_text;
    if (!flag_text.loadFromFile("files/images/flag.png")) {
        cout << "Error loading flag" << endl;
        exit(-1);
    }
    sf::Sprite flag;
    flag.setTexture(flag_text);


    sf::Texture tile_text;
    if (!tile_text.loadFromFile("files/images/tile_revealed.png")) {
        cout << "Error loading tile" << endl;
        exit(-1);
    }
    sf::Sprite tile;
    tile.setTexture(tile_text);


    sf::Texture mine_text;
    if (!mine_text.loadFromFile("files/images/mine.png")) {
        cout << "Error loading tile" << endl;
        exit(-1);
    }
    sf::Sprite mine;
    mine.setTexture(mine_text);


    for(int i = 0; i < width; i++){
        int y = 0;
        for(int j = 0; j < height; j++){

            if(check_against[i][j]==0){
                untile.setPosition(x, y);
                window2.draw(untile);
            }

            else if(check_against[i][j]==2){
                untile.setPosition(x, y);
                window2.draw(untile);
                flag.setPosition(x, y);
                window2.draw(flag);
            }

            else if(check_against[i][j]==1){
                tile.setPosition(x, y);
                window2.draw(tile);

                if(master[i][j]==-1){
                    mine.setPosition(x, y);
                    window2.draw(mine);
                    status = -1;
                }
                else if(master[i][j]>0 && master[i][j]<=8){
                    string file_name = "files/images/number_" + to_string(master[i][j]) + ".png";
                    sf::Texture num_text;
                    if (!num_text.loadFromFile(file_name)) {
                        cout << "Error loading tile" << endl;
                        exit(-1);
                    }
                    sf::Sprite num;
                    num.setTexture(num_text);
                    num.setPosition(x , y);
                    window2.draw(num);
                }
            }
            if(debug){ // idrl how to handle this yet, like what does debug mean??
                if(master[i][j]==-1){
                    untile.setPosition(x, y);
                    window2.draw(untile);
                    mine.setPosition(x, y);
                    window2.draw(mine);
                }
            }
            y += 32;
        }
        x += 32;
    }
}

int Gameboard::Get_Status(){
    if(status == -1){
        for(int i = 0; i < width; i++){
            for(int j = 0; j < height; j++){
                if(master[i][j] == -1){
                    check_against[i][j] = 1;
                }
            }
        }
        return -1;
    }
    for(int i = 0; i < width; i++){
        for(int j = 0; j < height; j++){
            if((check_against[i][j] == 0 && master[i][j] != -1) || (check_against[i][j] == 2 && master[i][j] != -1)){
                return 0;
            }
        }
    }
    for(int i = 0; i < width; i++){
        for(int j = 0; j < height; j++){
            if(master[i][j] == -1){
                check_against[i][j] = 2;
            }
        }
    }
    status = 1;
    flags = 0;
    return 1;
}

void Gameboard::Reset(){
    flags = mines;
    check_against.clear();
    Set_Check_Agasinst();
    master.clear();
    Set_Master_Board();
    status = 0;
    //reset timer as well
}

void Gameboard::Pasued_Board(){
    sf::Texture tile_text;
    if (!tile_text.loadFromFile("files/images/tile_revealed.png")) {
        cout << "Error loading tile" << endl;
        exit(-1);
    }
    sf::Sprite tile;
    tile.setTexture(tile_text);
    int x = 0;
    for(int i = 0; i < width; i++){
        int y = 0;
        for(int j = 0; j < height; j++){
            tile.setPosition(x, y);
            window2.draw(tile);
            y += 32;
        }
        x += 32;
    }
}

void Gameboard::Set_Post(vector<vector<int>> &checked, vector<vector<int>> &mastered){
    check_against = checked;
    master = mastered;
}

vector<vector<int>> Gameboard::Get_Post_Against(){
    return check_against;
}

vector<vector<int>> Gameboard::Get_Post_Master(){
    return master;
}
