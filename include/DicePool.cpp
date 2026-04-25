#ifndef DICEPOOL_CPP
#define DICEPOOL_CPP

#include <vector>
#include <string>
#include <unordered_map>
#include <utility>
#include "./Player.h"

using std::vector, std::unordered_map, std::string;

void DicePool::applyDieEffects(Player *pplayer, vector<int> diceValues) {
    // get effects to apply
    unordered_map<string, int> rolledEffects = {{"Health", 0}, {"Hack", 0}, {"Danger", 0}};
    string effect;
    for (int d: diceValues) {
        effect = this->dieEffects[d];
        rolledEffects[effect]++;
    }

    // apply effects to player
    if (rolledEffects["Danger"] < 3) {
        pplayer->increaseHealth(rolledEffects["Health"]);
        pplayer->increaseHack(rolledEffects["Hack"]);
    } else {
        pplayer->decreaseHealth(1);
    }
}
pair<int, int> DicePool::generatePlanetTest() {
    int num1 = std::experimental::randint(this->minFace * this->numDice, this->maxFace * this->numDice);
    int num2 = std::experimental::randint(this->minFace * this->numDice, this->maxFace * this->numDice);

    int testMin = std::min(num1, num2);
    int testMax = std::max(num1, num2);

    // TODO: also get other effects
    return std::make_tuple(testMin, testMax);
}
#endif
