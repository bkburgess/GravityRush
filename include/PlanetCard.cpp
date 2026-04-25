#ifndef PLANETCARD_H
#define PLANETCARD_H

#include <iostream>
#include "./PlanetCard.h"

void PlanetCard::testEffects (Player player, bool passed) {
    // Apply effects of passing a test
    if (passed) {
        player.increaseMomentum(1);
    }
}
unordered_map<string, int> PlanetCard::createPlanetEffects() {
    // create the set of effects that this planet will have on pass/fail
    // how many effects will planet apply
    int numEffects = randint(0, this->effectMaxSize.size()-1);
    std::set<int> effectsToApply_int;
    // random selection of effects, convert to string
    while (effectsToApply.size() < (ulong)numEffects) {
        effectsToApply_int.add(randint(0, this->effectsMaxSize.size()-1))
    }
    std::set<int> effectsToApply_str;
    for (int i: effectsToApply_int) {
        effectsToApply_str.add(this->effectList[i]);
    }
    // select thresholds
    unordered_map<string, int> effectsWithThresholds;
    for (string s: effectsToApply_str) {
        effectsWithThresholds[s] = randint(0, this->effectsMaxSize[s])); // TODO may result in increase effects and decrease effects
    }

}

bool PlanetCard::testCheck (int movement) { // TODO: maybe this should return full effect of test, rather than pass/fail
    // Check a player against a planet's test
    assert(movement > 0);
    if (this->testMax == -1) {
        return movement < this->testMin;
    } else if (this->testMin == -1) {
        return movement > this->testMax;
    }
    return ((movement > this->testMin) && (movement < this->testMax));
}
bool PlanetCard::testCheck (int movement, Player player, unordered_map<string, int> test) { // TODO: maybe this should return full effect of test, rather than pass/fail
    // name of param being tested : (value to test against, greater than)
    // Check a player against a planet's test
    bool testPassed = true;
    if (test.contains("movement>")) {
        if (!(movement > test["movement>"])) {
            testPassed = false;
        }
    }
    if (test.contains("movement<")) {
        if (!(movement < test["movement<"])) {
            testPassed = false;
        }
    }
    if (test.contains("hack>")) {
        if (!(player.getHack() > test["hack>"])) {
            testPassed = false;
        }
    }
    if (test.contains("hack<")) {
        if (!(player.getHack() < test["hack<"])) {
            testPassed = false;
        }
    }
    if (test.contains("momentum>")) {
        if (!(player.getMomentum() > test["momentum>"])) {
            testPassed = false;
        }
    }
    if (test.contains("momentum<")) {
        if (!(player.getMomentum() < test["momentum<"])) {
            testPassed = false;
        }
    }
    if (test.contains("health>")) {
        if (!(player.getHealth() > test["health>"])) {
            testPassed = false;
        }
    }
    if (test.contains("health<")) {
        if (!(player.getHealth() < test["health<"])) {
            testPassed = false;
        }
    }
    return testPassed;
}

void PlanetCard::peek(int id) {
    // Peek at the test for a planet
    assert(void("invalid id. ID must be an integer greater than 0", id > 0);
    this->peeked.push_back(id);
}
#endif
