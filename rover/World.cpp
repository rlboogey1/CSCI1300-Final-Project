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

bool World::worldReadFile(string filename) { //fixed errors
    ifstream file(filename);
    if(!file.is_open()) {
        cout << "No World File found. " << endl;
        return false; 
    }

    string line; 
    string firstLine;
    string pieces[2];

    getline(file,firstLine); //getting the first 2 lines which should be the width and height
    split(firstLine,' ', pieces, 2); 
    width = stoi(pieces[0]); //converts from string to int 
    height = stoi(pieces[1]);

    while(getline(file,line)) { //creating the world. 
        rows.push_back(line);
    }


    file.close();
    return true; 
}

char World::getCell(Location l) { //gets the cell
    return rows.at(l.getY()).at(l.getX());
}

int World::stepCost(char cell) {
    switch(cell){
        case '.': // plain
            return 0; 
        case '~':  // sand + 2
            return 2; 
        case '#': // rock can't go through
            return -1; 
        case '*': // hidden mystery must scan
            return 0; 
        case 'C': 
            return 0; 
        default: // can't go through walls
            return -1; 
    }
}

bool World::isOutOfBounds(Location& location) {
    return !location.isWithinBounds(width, height);
}

bool World::isLocationAChargingStation(Location &location) { 

    if(getCell(location) == 'C') { // made location equal to C
        return true;
    }
    else {
        return false;
    }
}

//will create a new read function so it can read from the world.txt file.