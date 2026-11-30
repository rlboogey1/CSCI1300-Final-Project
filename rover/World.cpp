//
// Created by William Wright on 10/28/26.
// Modified by Andy Carle for the final project.
//

// You may add, remove, or change these methods as long as you can explain why.

#include <iostream>
#include "Location.h"
#include "World.h"
#include "TextUtils.h"
#include <fstream>
using namespace std;

World::World() {
    width = 0;
    height = 0;
    
    // TODO (will need a different parameter list)
}

bool World::worldReadFile(string filename, vector<string> &lines) { //fixed errors
    ifstream file(filename);
    if(!file.is_open()) {
        cout << "No World File found. " << endl;
        return false; 
    }

    string line; 
    string firstLine;
    string pieces[2];

    getline(file,firstLine);
    split(firstLine,' ', pieces, 2);
    width = stoi(pieces[0]);
    height = stoi(pieces[1]);

    while(getline(file,line)) {
        lines.push_back(line);
    }


    file.close();
    return true; 
}

bool World::isOutOfBounds(Location& location) {
    return !location.isWithinBounds(width, height);
}

bool World::isLocationAChargingStation(Location &location) {
    return false; // TODO
}

//will create a new read function so it can read from the world.txt file.