#ifndef PLANETCARD_H
#define PLANETCARD_H

#include <vector>
#include "./Player.h"

using std::vector;

class PlanetCard {
private:
    int testMax = -1;
    int testMin = -1;
    bool revealed = false;
    vector<int> peeked;
    int planetId; //ID of planet, not of card
    // map<int, ???> planetEffects; //TODO: How do I implement this?o
    map<string, pair<int, bool>> planetEffects; //
    vector<string> effectList = {"health+", "health-", "momentum+", "momentum-", "hack+", "hack-", "peek"};
    map<string, int> effectMaxSize = {{"health+", 5}, {"health-", 5}, {"momentum+", 2}, {"momentum-", 2}, {"hack+", 2}, {"hack-", 2}, {"peek", -1}};
public:
    PlanetCard (int planetId, DicePool dicePool) {
        pair<int, int> testVals = dicePool.generatePlanetTest(); // TODO causes issues if numbes are equal
        this->testMin = testVals.first;
        this->testMax = testVals.second;
        this->planetId = planetId;
        this->planetEffects = createPlanetEffects();
    }
    map<string, int> createPlanetEffects ();
    void testEffects (Player player, bool passed); // Apply effects of passing a test
    bool testCheck (int movement, Player player, map<string, int> test); // Check a player against a planet's test
    bool testCheck (int movement); // Check a player against a planet's test
    void peek(int id); // Peek at the test for a planet
};
#endif
