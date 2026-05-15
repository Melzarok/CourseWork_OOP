#ifndef COURSEWORK_BOARD_H
#define COURSEWORK_BOARD_H

#include <iostream>
#include <vector>
#include "Ship.h"

enum CellState {
    EMPTY,
    SHIP,
    MISS,
    HIT
};

class Board {
    private:
    CellState board[10][10];
    std::vector<Ship> ships;
    int shipIndex[10][10];

    public:

    Board() {
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                board[i][j] = EMPTY;
                shipIndex[i][j] = -1;
            }
        }
    }

    void printBoard() {
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                switch (board[i][j]) {
                    case EMPTY:
                        std::cout << ". " ;
                        break;
                    case SHIP:
                        std::cout << "# ";
                        break;
                    case MISS:
                        std::cout << "0 ";
                        break;
                    case HIT:
                        std::cout << "X ";
                        break;
                }
            }
            std::cout << "\n";
        }
    }

    void printBoardHidden() {
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                switch (board[i][j]) {
                    case EMPTY:
                        std::cout << ". " ;
                        break;
                    case SHIP:
                        std::cout << ". ";
                        break;
                    case MISS:
                        std::cout << "0 ";
                        break;
                    case HIT:
                        std::cout << "X ";
                        break;
                }
            }
            std::cout << "\n";
        }
    }

    bool placeShip(int x, int y, int size, bool isHorizontal, bool silent = false) {

        if (x < 1 || x > 10 || y < 1 || y > 10) {
            if (!silent) std::cout << "Ви вийшли за межі поля" << std::endl;
            return false;
        }

        if (isHorizontal) {
            if ((x + size - 1) > 10) {
                if (!silent) std::cout << "Корабель виходить за межі дошки по горизонталі. Спробуйте ще раз" << std::endl;
                return false;
            }
        } else {
            if ((y + size - 1) > 10) {
                if (!silent) std::cout << "Корабель виходить за межі дошки по вертикалі. Спробуйте ще раз" << std::endl ;
                return false;
            }
        }

        for (int i = 0; i < size; i++) {
            int cx = isHorizontal ? x + i : x;
            int cy = isHorizontal ? y : y + i;

            // перевіряє квадрат 3x3 навколо клітинки
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    int nx = cx + dx;
                    int ny = cy + dy;
                    if ((nx >= 1 && nx <= 10) && (ny >= 1 && ny <= 10)) {
                        if (board[ny - 1][nx - 1] == SHIP) {
                            if (!silent) std::cout << "Поряд вже стоїть корабель!" << std::endl;
                            return false;
                        }
                    };

                }
            }
        }

        // Цикл розміщення
        for (int i = 0; i < size; i++) {
            if (isHorizontal) {
                // Х- вертикаль У - горизонталь. Для логіки. Для користувача навпаки
                board[y - 1][x + i - 1] = SHIP;
                shipIndex[y - 1][x + i - 1] = ships.size();
            } else {
                board[y + i - 1][x - 1] = SHIP;
                shipIndex[y + i - 1][x - 1] = ships.size();
            }
        }

        ships.push_back(Ship(size));
        return true;
        };

    bool shoot (int x, int y) {
        switch (board[y - 1][x - 1]) {
            case EMPTY:
                board[y - 1][x - 1] = MISS;
                return false;
            case SHIP:

                board[y - 1][x - 1] = HIT;
                int idx = shipIndex[y - 1][x - 1];
                ships[idx].hitNotification();

                if (ships[idx].isSunk()) {
                    for (int cy = 1; cy <= 10; cy++) {
                        for (int cx = 1; cx <= 10; cx++) {

                            if (shipIndex[cy-1][cx-1] == idx) {

                                for (int dx = -1; dx <= 1; dx++) {
                                    for (int dy = -1; dy <= 1; dy++) {
                                        int nx = cx + dx;
                                        int ny = cy + dy;
                                        if (nx >= 1 && nx <= 10 && ny >= 1 && ny <= 10) {
                                            if (board[ny-1][nx-1] == EMPTY) {
                                                board[ny-1][nx-1] = MISS;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

                return true;
        }

    }

    bool allShipsSunk() {
        if (ships.empty()) return false;
        for (int i = 0; i < ships.size(); i++) {
            if (!ships[i].isSunk()) {
                return false;
            }

        }
        return true;
    }

    bool isAlreadyShot(int x, int y) {
        return board[y - 1][x - 1] == MISS || board[y - 1][x - 1] == HIT;
    }

    CellState getCell(int x, int y) {
        return board[y - 1][x - 1];
    }

    //метод який перевіряє чи потоплений корабель
    bool isCellSunk(int x, int y) {
        int shipIdx = shipIndex[y - 1][x - 1];

        if (shipIdx == -1) return false;

        return ships[shipIdx].isSunk();
    }
};

#endif