#ifndef BOARD_H
#define BOARD_H

#include <unordered_map>
#include <utility>
#include <vector>

using std::unordered_map, std::vector, std::pair, std::make_pair;

class Board {
private:
    int numPlanets;
    unordered_map<int, vector<pair<int, int>>> adjList = this->createAdjList();
public:
    Board () {
        this->adjList = createAdjList();
        this->numPlanets = this->adjList.size();
    }
    Board (int numPlanets, bool preset) {
        this->numPlanets = numPlanets;
        this->adjList = adjList;
    }
    Board (int numPlanets, unordered_map<int, vector<pair<int, int>>> adjList) {
        this->numPlanets = numPlanets;
        this->adjList = adjList;
    }
    unordered_map<int, vector<pair<int, int>>> getAdjList() {
        return this->adjList;
    }
    int getNumPlanets() {
        return this->numPlanets;
    }
    unordered_map<int, vector<pair<int, int>>> createAdjList() {
        unordered_map<int, vector<pair<int, int>>> adj;
        vector<pair<int, int>> destinations = {make_pair(1, 10), make_pair(2, 10)}; // dest for 0
        adj[0] = {destinations};
        destinations = {make_pair(1, 10), make_pair(2, 10)}; // dest for 1
        adj[1] = {destinations};
        destinations = {make_pair(3, 10)}; // dest for 2
        adj[2] = {destinations};
        destinations = {make_pair(3, 10), make_pair(4, 20)}; // dest for 3
        adj[3] = {destinations};
        destinations = {make_pair(4, 10)}; // dest for 4
        adj[4] = {destinations};
        destinations = {make_pair(5, 10), make_pair(6, 10)}; // dest for 5
        adj[5] = {destinations};
        destinations = {make_pair(7, 10), make_pair(8, 10), make_pair(9, 10)}; // dest for 6
        adj[6] = {destinations};
        destinations = {make_pair(8, 10), make_pair(9, 10)}; // dest for 7
        adj[7] = {destinations};
        destinations = {make_pair(10, 10)}; // dest for 8
        adj[8] = {destinations};
        destinations = {make_pair(10, 15), make_pair(11, 15)}; // dest for 9
        adj[9] = {destinations};
        destinations = {make_pair(11, 10)}; // dest for 10
        adj[10] = {destinations};
        destinations = {make_pair(12, 10)}; // dest for 11
        adj[11] = {destinations};
        destinations = {}; // dest for 12 (FINISH)
        adj[12] = {destinations};
        return adj;
    }
};
#endif
