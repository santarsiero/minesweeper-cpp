#include <SFML/Graphics.hpp>
#include <string>
using namespace std;

class Welcome {
public:
    Welcome(int width, int height);
    sf::Text getText1();
    sf::Text getText2();
    sf::Text getText3();
    bool empty_name();
    void updateName(char key);
    string getName();

private:
    sf::Font font;
    sf::Text text1;
    sf::Text text2;
    sf::Text text3;
    string name;
    int width, height;
    int size;

    void setText(sf::Text &text, float x, float y);
};
