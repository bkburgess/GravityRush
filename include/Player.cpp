#ifndef PLAYER_CPP
#define PLAYER_CPP

#include <vector>
#include <utility>
#include <iostream>

#include "./Board.h"
#include "./Player.h"
#include "./Position.h"

using std::vector, std::pair, std::get, std::cout, std::cin;

void Player::move(int dist, Board board) {
    // Get pos values
    int branch = this->pos.branch;
    int lastPlanet = this->pos.lastPlanet;
    int branchProgress = this->pos.branchProgress + dist; // TODO make sure the progress actually gets updated

    // Get board values
    vector<pair<int, int>> parallelBranches = board.getAdjList()[lastPlanet];
    pair<int, int> boardBranch = parallelBranches[branch];
    int branchLength = get<1>(boardBranch);

    // Logic
    if (branchProgress >= branchLength) {
        // set branch progress and last planet
        this->pos.branchProgress -= branchLength;
        int nextPlanet = get<0>(boardBranch);
        this->pos.lastPlanet = nextPlanet;

        // Need to choose branch
        if (board.getAdjList()[lastPlanet].size() > 1) {
            cout << "Which branch do you choose?\n";
            cin >> this->pos.branch;
        } else {
            this->pos.branch = 0;
        }
    }
    cout << "Your position is";
    cout << "\nLast Planet: " << this->pos.lastPlanet;
    cout << "\nBranch: " << this->pos.branch;
    cout << "\nProgress: " << this->pos.branchProgress;
}
#endif
