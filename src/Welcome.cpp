#include "Welcome.h"
#include <iostream>
#include <cctype>
using namespace std;

// Helper function to set the text position
void Welcome::setText(sf::Text &text, float x, float y) {
    sf::FloatRect textRect = text.getLocalBounds();
    text.setOrigin(textRect.left + textRect.width / 2.0f, textRect.top + textRect.height / 2.0f);
    text.setPosition(sf::Vector2f(x, y));
}

// Constructor
Welcome::Welcome(int w, int h) : width(w), height(h), name("|"), size(0) {
    if (!font.loadFromFile("files/font.ttf")) {
        std::cout << "Error loading font" << std::endl;
        exit(-1);
    }

    // Setup text1 ("WELCOME TO MINESWEEPER!")
    text1.setFont(font);
    text1.setCharacterSize(24);
    text1.setFillColor(sf::Color::White);
    text1.setStyle(sf::Text::Bold | sf::Text::Underlined);
    text1.setString("WELCOME TO MINESWEEPER!");
    setText(text1, width * 32 / 2, (height * 32 + 100) / 2 - 150);

    // Setup text2 ("Enter your name:")
    text2.setFont(font);
    text2.setCharacterSize(20);
    text2.setFillColor(sf::Color::White);
    text2.setStyle(sf::Text::Bold);
    text2.setString("Enter your name:");
    setText(text2, width * 32 / 2, (height * 32 + 100) / 2 - 75);

    // Setup text3 (user input)
    text3.setFont(font);
    text3.setCharacterSize(18);
    text3.setFillColor(sf::Color::Yellow);
    text3.setStyle(sf::Text::Bold);
    text3.setString(name);
    setText(text3, width * 32 / 2, (height * 32 + 100) / 2 - 45);
}

// Getter for text1
sf::Text Welcome::getText1() {
    return text1;
}

// Getter for text2
sf::Text Welcome::getText2() {
    return text2;
}

// Getter for text3
sf::Text Welcome::getText3() {
    return text3;
}

bool Welcome::empty_name(){
    if(size == 0){
        return false;
    }
    return true;
}


// Update the user's name based on input
void Welcome::updateName(char key) {
    if (key == 10 && name != "|" && size>0) {
        std::cout << "Name entered: " << name << std::endl;
    }
    else if (key == 8 && name.size() > 0) { // Backspace
        name.pop_back();
        size--;
    }
    else if (std::isalpha(key) && size < 10) {
        if (size == 0) {
            name = "";
            name += std::toupper(key);
        } else {
            name += std::tolower(key);
        }
        size++;
    }

    if(name!="|"){
      text3.setString(name + "|");
        setText(text3, width * 32 / 2, (height * 32 + 100) / 2 - 45);
    }

}

string Welcome::getName(){
    return name;
}



