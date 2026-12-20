#pragma once
#include <vector> 
#include "GameState.h"
#include <random>

class C4_Node {
    private:
    float wins; //half win for a draw
    int visits;
    bool isEndState;
    int activePlayer;
    int simulationWinner;

    C4_Node* parent;
    std::vector<C4_Node*> branches; //child nodes 
    GameState worldState;
    
    void generatePossibleMoves();
    
    public:
    C4_Node();
    ~C4_Node();

    void setGameState(GameState newState);
    GameState getGameState() { return worldState; }

    bool getIsEndState() { return isEndState; }
    std::vector<C4_Node*> getBranches() { return branches; }
    float getWins() { return wins; }
    int getVisits() { return visits; }
    int getActivePlayer() { return activePlayer; }
    void setParent(C4_Node* newParent) { parent = newParent; }
    void setActivePlayer(int active) { activePlayer = active; }


    // MCTS steps
    C4_Node* Select(float explorationParameter);
    C4_Node* Expand(std::mt19937& mt);
    void Simulate(std::mt19937& mt);
    void Backpropagate(int results);

    // tree functions
    C4_Node* FindHighestRankingChild(bool UCTByWinRate);
    void resetNode();
    void CalcResult();

    std::vector<int> availableMoves; // unexplored branches
};