//
// Created by William Wright on 10/28/26.
//
#include <iostream>
#include <fstream> //ADDEDD
#include <vector> //ADDED
#include <string> //ADDED
using namespace std;

#include "Location.h"
#include "Mission.h"

bool Mission::missionReadFile(string filename, vector<string>& lines) { ///ADDED FUNCTION
    ifstream file(filename);
    if(!file.is_open()) {
        return false; 
    }

    string line; 
    while(getline(file,line)) {
        lines.push_back(line);
    }
    file.close();
    return true; 
}

Mission::Mission(string theCommands) { // Parameterized Constructor that takes the string command
    commands = theCommands;
}

bool Mission::isQuit() { // if user types "quit" 
    return commands == "quit";
}

string Mission::getStatus() { // prints the status of the code. 
    string status = "-----Mission Complete!-----\n";
    status += "Number of Successful Commands: " + to_string(numSuccessfulCommands) + "\n";
    if (goalReached) {
        status += "Goal reached!\n";
    }
    return status;
}

string Mission::getCommands() { //return commands
    return commands;
}

Location &Mission::getGoal() { // return the goal 
    return goal;
}

void Mission::setGoal(Location& newGoal) { //setting new goal
    goal = newGoal;
}

void Mission::setGoalReached(bool successOrFailure) { // set if goal is reached
    goalReached = successOrFailure;
}

string Mission::getGoalReached(bool successOrFailure) {
    if(successOrFailure){
        return "Yes";
    }
    else {
        return "No";
    }
}

void Mission::incrementSuccessfulCommandCount() { // Count Sucessful commands
    numSuccessfulCommands++;
}

void Mission::incrementRejectedCommandCount() { //added
    numRejectedCommands++;
}

int Mission::getSuccessfulCount() {
    return numSuccessfulCommands;
}

int Mission::getRejectedCount(){
    return numRejectedCommands;
}

bool Mission::isGoalReached() {
    return goalReached;
}

// list
// include fstream so I can use ifstream to read from the file
// create a new bool function to copy file into the vector so functions from other files can read off the vector
//added include <string> and <vector> so I can use vectors 