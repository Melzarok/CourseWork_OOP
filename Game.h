#ifndef COURSEWORK_GAME_H
#define COURSEWORK_GAME_H
#include "Board.h"
#include <iostream>
#include <cstdlib>
#include <SFML/Graphics.hpp>


class Game {
    enum GameState {SETUP, PLAYING, GAMEOVER};
private:
    sf::Font font;
    Board playerBoard;
    Board aiBoard;

    int firstHitX = -1;
    int firstHitY = -1;
    int lastHitX = -1;
    int lastHitY = -1;

    bool hasTarget = false;

    bool playerTurn;
    GameState state = SETUP;
    int shipSizes[10] = {4, 3, 3, 2, 2, 2, 1, 1, 1, 1};
    int currentShipIndex = 0;
    bool isHorizontal = true;

public:

    Game() {
        font.loadFromFile("C:/Windows/Fonts/arial.ttf");
        setupAI();
    }

    void setupAI() {
        int x, y;
        bool isHorizontal;
        int direction; // 1 = горизонтально, 0 = вертикально
        int shipSizes[] = {4, 3, 3, 2, 2, 2, 1, 1, 1, 1};

        for (int i = 0; i < 10; i++) {

            bool placed = false;
            while (!placed) {
               x = rand() % 10 + 1;
               y = rand() % 10 + 1;
               direction = rand() % 2;

               isHorizontal = (direction == 1);
               placed = aiBoard.placeShip(x, y, shipSizes[i], isHorizontal, true);

            }
        }
    };

    void printBoard() {
        playerBoard.printBoard();
    };

    void draw(sf::RenderWindow& window) {
        int cellSize = 40;
        int offsetX = 60;  // відступ лівого поля
        int offsetY = 50;  // відступ зверху

        // Дошка гравця
        for (int y = 1; y <= 10; y++) {
            for (int x = 1; x <= 10; x++) {

                sf::RectangleShape cell(sf::Vector2f(cellSize, cellSize));
                cell.setPosition(offsetX + (x-1) * cellSize, offsetY + (y-1) * cellSize);

                // рамка для кожної клітинки
                cell.setOutlineThickness(-1.f); // -1 для контуру всередині клітинки
                cell.setOutlineColor(sf::Color::Black);

                // Колір самої клітинки залежно від стану
                switch (playerBoard.getCell(x, y)) {
                    case EMPTY: cell.setFillColor(sf::Color(220, 220, 220)); break;
                    case SHIP:  cell.setFillColor(sf::Color(100, 100, 100)); break;
                    case MISS:  cell.setFillColor(sf::Color::Blue); break;
                    case HIT:
                        if (playerBoard.isCellSunk(x, y)) {
                            cell.setFillColor(sf::Color::Red);
                        } else {
                            cell.setFillColor(sf::Color(255, 150, 150)); // рожевий - влучання
                        }
                        break;
                }
                window.draw(cell);
            }
        }

        int offsetX2 = 572; // праве поле

        //  Дошка AI
        for (int y = 1; y <= 10; y++) {
            for (int x = 1; x <= 10; x++) {
                sf::RectangleShape cell(sf::Vector2f(cellSize, cellSize));
                cell.setPosition(offsetX2 + (x-1) * cellSize, offsetY + (y-1) * cellSize);


                cell.setOutlineThickness(-1.f);
                cell.setOutlineColor(sf::Color::Black);

                switch (aiBoard.getCell(x, y)) {
                    case EMPTY: cell.setFillColor(sf::Color(220, 220, 220)); break;
                    case SHIP:  cell.setFillColor(sf::Color(220, 220, 220)); break; // приховано кораблі
                    case MISS:  cell.setFillColor(sf::Color::Blue); break;
                    case HIT:
                        if (aiBoard.isCellSunk(x, y)) {
                            cell.setFillColor(sf::Color::Red);
                        } else {
                            cell.setFillColor(sf::Color(255, 150, 150)); // рожевий - влучання
                        }
                        break;
                }
                window.draw(cell);
            }
        }

        sf::Text text;
        text.setFont(font);
        text.setCharacterSize(20);
        text.setFillColor(sf::Color::Black);
        text.setPosition(60, 15);
        if (state == SETUP) {
            text.setString("Ship size: " + std::to_string(shipSizes[currentShipIndex]));
            window.draw(text);
        }
    }

    void handlePlayerClick(int mouseX, int mouseY) {
        if (state == GAMEOVER) return;

        if (state == SETUP) {
            int gridX = (mouseX - 60) / 40 + 1;
            int gridY = (mouseY - 50) / 40 + 1;

            if (gridX <= 0 || gridX > 10 || gridY <= 0 || gridY > 10) return;

            if (playerBoard.placeShip(gridX, gridY, shipSizes[currentShipIndex], isHorizontal)) {
                currentShipIndex++;
                isHorizontal = true;
                if (currentShipIndex >= 10) {
                    state = PLAYING;
                }
            };
        } else if (state == PLAYING) {
            if (mouseX < 572 || mouseX > 572 + 400) return;

            int gridX = (mouseX - 572) / 40 + 1;
            int gridY = (mouseY - 50) / 40 + 1;


            if (aiBoard.isAlreadyShot(gridX,gridY)) return;

            aiBoard.shoot(gridX, gridY);

            if (aiBoard.allShipsSunk()) {
                state = GAMEOVER;
                std::cout << "Ви перемогли" << std::endl;
                return;
            }


            int ax, ay;
            bool foundTarget = false;
            int dirs[4][2] = {{0,-1}, {0,1}, {-1,0}, {1,0}};
            if (hasTarget) {

                for (int i = 3; i > 0; i--) {
                    int j = rand() % (i + 1);
                    std::swap(dirs[i][0], dirs[j][0]);
                    std::swap(dirs[i][1], dirs[j][1]);
                }

                for (int i = 0; i < 4; i++) {
                    int nx = lastHitX + dirs[i][0];
                    int ny = lastHitY + dirs[i][1];
                    if (nx >= 1 && nx <= 10 && ny >= 1 && ny <= 10 && !playerBoard.isAlreadyShot(nx, ny)) {
                        ax = nx;
                        ay = ny;
                        foundTarget = true;
                        break;
                    }
                }

            }

            if (!foundTarget) {
                if (hasTarget) {

                    lastHitX = firstHitX;
                    lastHitY = firstHitY;

                    // шукаємо сусіда знову від першого влучання
                    for (int i = 0; i < 4; i++) {
                        int nx = firstHitX + dirs[i][0];
                        int ny = firstHitY + dirs[i][1];
                        if (nx >= 1 && nx <= 10 && ny >= 1 && ny <= 10
                            && !playerBoard.isAlreadyShot(nx, ny)) {
                            ax = nx;
                            ay = ny;
                            foundTarget = true;
                            break;
                            }
                    }
                }

                if (!foundTarget) {
                    do {
                        ax = rand() % 10 + 1;
                        ay = rand() % 10 + 1;
                    } while (playerBoard.isAlreadyShot(ax, ay));
                }
            }

            bool AiHit = playerBoard.shoot(ax, ay);

            if (AiHit) {

                if (!hasTarget) {
                    firstHitX = ax;
                    firstHitY = ay;
                }

                hasTarget = true;
                lastHitX = ax;
                lastHitY = ay;

                if (playerBoard.isCellSunk(ax, ay)) {
                    hasTarget = false;
                }
            }

            if (playerBoard.allShipsSunk()) {
                state = GAMEOVER;
                std::cout << "AI переміг" << std::endl;
            }
        }

        // !! ДОДАТИ ЛОГІКУ, КОЛИ ВЖЕ ЗНАЄ НАПРЯМОК КОРАБЛЯ, ЙТИ ДО ПОТОПЛЕННЯ КОРАБЛЯ АБО ПРОМАХУ


    }

    void toggleDirection() {
        if (state == SETUP) {
            isHorizontal = !isHorizontal;
        }
    }
};

#endif //COURSEWORK_GAME_H