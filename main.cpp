#include <iostream>
#include <vector>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <SFML/Graphics.hpp>
#include "Game.h"

int main() {
    system("chcp 65001 > nul");
    SetConsoleOutputCP(65001);

    srand(time(0));
    Game game;
    sf::RenderWindow window(sf::VideoMode(1024, 768), "Sea battle");


    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if ( event.type == sf::Event::MouseButtonPressed ) {
                int mouseX = 0;
                int mouseY = 0;

                mouseX = event.mouseButton.x;
                mouseY = event.mouseButton.y;

                game.handlePlayerClick(mouseX, mouseY);
            }

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Space) {
                    game.toggleDirection();
                }
            }
        }
        window.clear(sf::Color::White);
        game.draw(window);
        window.display();
    }




    return 0;
}

