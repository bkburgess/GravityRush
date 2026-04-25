#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "../include/Position.h"
#include "../include/Board.h"

using std::string;

class Player {
private:
    string playerName;
    int id;
    int health = 5;
    int momentum = 0;
    int hack = 0;
    bool isActive = false;
    Position pos;
public:
    string getName() {
        return this->playerName;
    }
    void setName(string name) {
        this->playerName = name;
    }
    int getHack() {
        return this->hack;
    }
    void setHack(int newHack) {
        assert(newHack >= 0);
        this->hack = newHack;
    }
    void increaseHack(int increase) {
        this->hack = std::min(this->hack + increase, 10);
    }
    void decreaseHack(int decrease) {
        this->hack = std::max(this->hack - decrease, 0);
    }
    int getHealth() {
        return this->health;
    }
    void setHealth(int newHealth) {
        assert(newHealth >= 0);
        this->health = newHealth;
    }
    void increaseHealth(int increase) {
        this->health = std::min(this->health + increase, 5);
    }
    void decreaseHealth(int decrease) {
        this->health = std::max(this->health - decrease, 0);
    }
    int getMomentum() {
        return this->momentum;
    }
    void setMomentum(int newMomentum) {
        assert(newMomentum > 0);
        this->momentum = newMomentum;
    }
    void increaseMomentum(int increase=1) {
        this->momentum = std::min(this->momentum + increase, 10);
    }
    void decreaseMomentum(int decrease) {
        this->momentum = std::max(this->momentum - decrease, 0);
    }
    Position getPosition() {
        return this->pos;
    }
    Player(string playerName, int id) {
        assert(id >= 0);
        this->playerName = playerName;
        this->id = id;
    }

    void move(int dist, Board board);
};
#endif
