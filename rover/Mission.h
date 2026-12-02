//
// Created by William Wright on 10/28/26.
//

#ifndef CSCI1300_CS1_MISSION_H
#define CSCI1300_CS1_MISSION_H

#include <string>
#include <vector> //added
#include "Location.h"
using namespace std;


class Mission {
    Location goal;
    string commands;
    bool goalReached = false;
    int numSuccessfulCommands = 0;
    int numRejectedCommands = 0; 

public:
    Mission(string theCommands);
    bool isQuit();
    bool missionReadFile(string filename, vector<string>& lines);
    string getStatus();
    string getCommands();
    Location& getGoal();
    void setGoal(Location& newGoal);
    void setGoalReached(bool successOrFailure);
    void incrementSuccessfulCommandCount();
    void incrementRejectedCommandCount();
    int getSuccessfulCount();
    int getRejectedCount();
    string getGoalReached(bool successOrFailure);
    bool isGoalReached();
};

#endif //CSCI1300_CS1_MISSION_H

// list 
// create a vector for storage in the private 
