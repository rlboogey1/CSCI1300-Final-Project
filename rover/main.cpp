//
// Rover Expedition: starter main program.
//
// Build and run from the Graphics1300 folder with:
//     build.bat rover          (Windows)
//     bash build.sh rover      (Mac or Linux)
// The program runs from inside the rover folder, so it finds world.txt and
// missions.txt there.
//

#include <iostream>
#include <string> //ADDED
#include <vector> //ADDED
#include <fstream>
using namespace std;

#include "graphics/Window.h"
#include "graphics/Color.h"

#include "Location.h"
#include "World.h"
#include "Direction.h"
#include "Mission.h"
#include "Rover.h"
#include "WorldView.h"

void addSummaryLine(string filename, int row, Rover& rover, Mission& mission){
    ofstream out(filename, ios::app);
    out << row << ","
        << mission.getCommands() << ","
        << mission.getGoal().getX() << ","
        << mission.getGoal().getY() << ","
        << mission.getSuccessfulCount() << ","
        << mission.getRejectedCount() << ","
        << mission.getGoalReached(mission.isGoalReached()) << ","
        << rover.getBattery()
        << endl;

    out.close();

}

int main() {
    const int WINDOW_WIDTH = 1100;
    const int WINDOW_HEIGHT = 1000;

    // TODO: load the world from world.txt.
    World mars; 
    vector<string> lines1; 
    if (!mars.worldReadFile("world.txt")) { // one of the bugs. Couldn't get the correct world size from world.txt
        cout << "No World File Found." << endl;
        return 1; 
    }

    Location startingLocation{0, 0}; //starting in the top left corner
    Rover rover(mars, startingLocation, Direction::EAST, 40);
    
    // TODO: load the missions from missions.txt.
    vector<Mission> missions;
    vector<string> lines;
    Mission readerMission("");

    if(!readerMission.missionReadFile("missions.txt",lines)) { //checks if there is mission.txt file
        cout << "No Mission File Found." << endl;
        return 1; 
        }

    for(int i = 0; i < lines.size(); i++) { //goes through missions.txt
        missions.push_back(Mission(lines[i])); //adds to the missions vector
    }
    cout << "Loaded " << lines.size() << " missions." << endl; 

    Window window(WINDOW_WIDTH, WINDOW_HEIGHT, "Rover Expedition");
    WorldView view(mars, rover);


    //////////////////

    int missionIndex = 0; 
    int commandIndex = 0; 
    bool autoRun = false; 
    double timer = 0; 
    bool missionFinished = false; 
    Location pos; 
    Direction heading;
    bool goalSet = false;

    view.clearPath();
    view.addToPath(rover.getLocation());

    ofstream header("mission_summary.csv");
    header << "mission,commands,goal_x,goal_y,successful,rejected,goal_reached,battery" << endl; 
    header.close();

    while (window.isOpen()) {
        // 1. Update: read input and change the program's state.
        if (window.wasKeyPressed(Key::Escape)) {
            window.close();
        }
        
        //for (int i = 0; i < missions.size(); i++) { //loop that runs the commands 
            //rover.executeMission(missions[i]);
            //view.setMissionInfo(missions[i].getCommands(),i + 1, missions.size());
            //addSummaryLine("mission_summary.csv",i + 1, rover, missions[i]);
            //cout << "Mission Complete!" << endl;
    //}

        
        string cmds = "";
    
        if(window.wasKeyPressed(Key::Space) && missionIndex < missions.size() && !missionFinished) { //runs through one command 
            cmds = missions[missionIndex].getCommands();
            if(commandIndex >= cmds.size()) {
                cout << "Mission Complete!" << endl;
                cout << "Goal reached: " << missions[missionIndex].getGoalReached(missions[missionIndex].isGoalReached()) <<endl; 
                missionFinished = true; 
            }
            else {
                char letter = cmds[commandIndex];
                bool ok = rover.executeCommand(letter);   
                view.addToPath(rover.getLocation());
                string result = "command " + string(1, letter);
                if (ok) {
                    result += " succeeded";
                }
                else {
                    result += " rejected";
                }
                commandIndex++;
                view.setLastResult(result);
            }
            
        }
        /////// Auto Run 
        if(window.wasKeyPressed(Key::Enter)) {
            autoRun = true; 
        }

        if (autoRun && missionIndex < missions.size() && !missionFinished) {
            timer +=window.getDeltaTime();
            if (timer >= 0.3) {
                timer = 0; 
                cmds = missions[missionIndex].getCommands();
                if(commandIndex >= cmds.size() ) {
                    cout <<"Mission Complete!" << endl;
                    cout << "Goal reached: " << missions[missionIndex].getGoalReached(missions[missionIndex].isGoalReached()) <<endl; 
                    missionFinished = true; 
                    autoRun = false; 
                }
                else {
                    char letter = cmds[commandIndex];
                    bool ok = rover.executeCommand(letter);   
                    view.addToPath(rover.getLocation());
                    string result = "command " + string(1, letter);
                    if (ok) {
                        result += " succeeded";
                    }
                    else {
                        result += " rejected";
                    }
                    commandIndex++;
                    view.setLastResult(result);
                }
            }
        }
        ///////

        if(window.wasKeyPressed('N') && missionFinished) {
            addSummaryLine("mission_summary.csv", missionIndex + 1, rover, missions[missionIndex]); 
            if(missionIndex + 1 >= missions.size()) {
                missionFinished = false; 
                commandIndex = 0; 
                missionIndex++;
                timer = 0; 
                cout << "No Missions Found." << endl;
            }
            else{
                missionFinished = false; 
                commandIndex = 0; 
                missionIndex++;
                timer = 0; 
                cout << "Next Mission loaded" << endl;
                view.clearPath();
                view.addToPath(rover.getLocation());
            }
        }

        if(window.wasMouseClicked() && missionIndex < missions.size() && !missionFinished) {
            Point mouse = window.getMousePosition();
            Location clicked = view.pixelToCell(mouse);

            if(!mars.isOutOfBounds(clicked) && mars.getCell(clicked) != '#') {
                missions[missionIndex].setGoal(clicked);
                view.setGoal(clicked);
                cout << "Goal set to " << clicked.toString() << endl;
                goalSet = true;
            }
        }
        
        if(missionIndex < missions.size()) {
            view.setMissionInfo(missions[missionIndex].getCommands(), missionIndex + 1, missions.size()); // the panel 
            view.setNextIndex(commandIndex); // shows the next line
            view.currentBatteryText(rover.getBattery());
            view.currentXandY(pos.getX(),pos.getY());
            Location goal = missions[missionIndex].getGoal();
            if (goalSet && rover.isAtLocation(goal)) {
                missions[missionIndex].setGoalReached(true);
            }
            
        }

            // 2. Clear, 3. draw, 4. show.
            window.clear(Color::Black);
            view.draw(window);
            window.update();
        }


    return 0;
}

