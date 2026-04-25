#include <iostream>
#include <experimental/random>
#include <unordered_map>
#include <string>
#include <cassert>
#include <numeric>

#include "../include/Player.h"
#include "../include/Player.cpp"
#include "../include/DicePool.h"
#include "../include/DicePool.cpp"
#include "../include/PlanetCard.h"
#include "../include/Board.h"

using std::cout, std::cin, std::string, std::unordered_map, std::vector;

// Roll dice [single[x], reroll[x]]
// create players [x]
// create track [x]
// turn structure [ ]
// hacking options [ ]
// create planets and tests [planets[x], tests[ ]]

// enum hackOption {}
struct hackOption {
    int id;
    string name;
    int cost;
    string effect;
};


void displayDice (int numDice, int j, vector<int> diceValues) {

    cout << "Results after roll " << j << " are:\n";
    cout << "index: ";
    for (int k = 0; k < numDice; k++) {
        cout << k << " ";
    }
    cout << "\n";
    cout << "value: ";
    for (int k = 0; k < numDice; k++) {
        cout << diceValues[k] << " ";
    }
    cout << "\n";
}

vector<int> selectReroll(int numDice, vector<int> toRoll) {
    cout << "Which dice do you want to reroll (select indices, enter -1 to finish)?\n";
    // TODO: 3 different behaviors depending on whether -1 is alone, following a valid entry (same line), or a new entry after a valid entry
    // TODO swap all uses of cin to stringstream
    int lastInput = -100;
    while (lastInput != -1) {
        cin >> lastInput;
        if (lastInput == -1 && toRoll.empty()) {
            break;
        } else if (lastInput > 0 && lastInput < numDice) {
            toRoll.push_back(lastInput);
            break;
        } else if (lastInput == -1) {
            break;
        } else {
            cout << "You've entered an invalid index. Choose from the range 0 to " << numDice-1 << "\n";
        } // TODO sometimes spins into infinite loop
    }
    return toRoll;
}

int main() {
    // Set up players
    int numPlayers;
    cout << "How many players?\n";
    cin >> numPlayers;
    assert(numPlayers > 0);
    cout << "What are the players' names?\n";
    vector<string> playerNames;
    for (int i=0; i < numPlayers; i++) {
        string name;
        cin >> name;
        playerNames.push_back(name);
    }
    assert(playerNames.size() == (ulong)numPlayers);
    vector<Player*> playerList;
    for (int i = 0; i < numPlayers; i++) {
        Player *pplayer = new Player(playerNames[i], i);
        playerList.push_back(pplayer);
    }

    // Set up dice pool
    unordered_map<int, string> dieEffects;
    int dieMin = 0;
    int dieMax = 2;
    int numDice = 5;
    int numRolls = 3;
    for (int i = dieMin; i < dieMax; i++) {
        dieEffects[i] = "";
    }
    DicePool dicePool;

    // Set up board
    Board board;

    // code for a single turn
    vector<int> toRoll;
    vector<int> diceValues;
    vector<int> newValues;
    bool running = true;
    while (running) {
        cout << playerList[0]->getHealth() << "\n";
        for (Player* pplayer: playerList) {

            // set up for initial roll
            for (int j = 0; j < numDice; j++) {
                toRoll.push_back(j);
                diceValues.push_back(-1);
            }

            // handle roll values and rerolls
            for (int j = 1; j <= numRolls; j++) {
                // Get new values from the dice
                newValues = dicePool.rollPool(toRoll.size());
                for (int k=0; k < (int)toRoll.size(); k++) {
                    diceValues[toRoll[k]] = newValues[k];
                }
                toRoll.clear(); // TODO maybe change this to a set and cast when needed?

                // Show dice values
                displayDice(numDice, j, diceValues);

                // Select Dice to reroll
                toRoll = selectReroll(numDice, toRoll);
                if (toRoll.empty()) {
                    break;
                }
            }

            // Gain resources
            dicePool.applyDieEffects(pplayer, diceValues);

            // hack
            cout << "What hacking ability do you want to use?\n";
            cout << "0:(0) - No Hacking\n";
            cout << "1:(5) - Peek at Planet\n";
            cout << "2:(8) - Reduce Opponent Momentum\n";
            cout << "3:(12) - Opponent Takes 1 Damage\n";
            int hackChoice;
            cin >> hackChoice;
            if (hackChoice == 1 || hackChoice == 2) {
                // TODO implement hacking
                // choose a target opponent
            } else if (hackChoice == 3) {
                // choose a planet
            }

            // update positions
            int totalMove = std::accumulate(diceValues.begin(), diceValues.end(), 0);
            pplayer->move(totalMove, board);

            // Check win condition
            if (pplayer->getPosition().lastPlanet >= board.getNumPlanets() - 1) {
                // They've won!
                cout << "Player " << pplayer->getName() << "wins!\n";
                running = false;
                break;
            }
        }
    }
    return 0;
}
