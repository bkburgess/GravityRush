#ifndef DICEPOOL_H
#define DICEPOOL_H

#include <unordered_map>
#include <string>
#include <experimental/random>
#include <cassert>
#include <vector>

#include "./Player.h"

using std::unordered_map, std::vector, std::string;

class DicePool {
private:
    int numFaces;
    int minFace;
    int maxFace;
    int numDice;
    unordered_map<int, string> dieEffects;

public:
    DicePool(int numFaces=3, int numDice=5, unordered_map<int, string> dieEffects={{this->minFace, "Heal"}, {this->minFace+1, "Hack"}, {this->maxFace, "Danger"}}) {
        assert(dieEffects.size() <= (ulong)(maxFace - minFace + 1));
        assert(dieEffects.size() <= (ulong)(numFaces));
        this->numFaces = numFaces;
        this->minFace = 0;
        this->maxFace = 2;
        this->dieEffects = dieEffects;
        this->numDice = numDice;
    }
    int rollDie() {
        return std::experimental::randint(this->minFace, this->maxFace);
    }
    vector<int> rollPool(int num) {
        assert(num <= this->numDice);
        std::vector<int> rolls;
        for (int i = 0; i<num; i++) {
            rolls.push_back(rollDie());
        }
        return rolls;
    }
    void applyDieEffects(Player* player, vector<int> diceValues);
    pair<int, int> generatePlanetTest();
};
#endif
