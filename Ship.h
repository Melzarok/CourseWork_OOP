#ifndef COURSEWORK_SHIP_H
#define COURSEWORK_SHIP_H

class Ship {
private:
    int size;
    int hits = 0;
public:
    Ship(int size) {
        this->size = size;
    }

    bool isSunk() {
        return hits >= size;
    };

    void hitNotification() {
        hits++;
    };

};

#endif //COURSEWORK_SHIP_H