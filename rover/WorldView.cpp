//
// WorldView draws the world, the rover, and the status panel.
//

#include <algorithm>
#include <cmath>
#include <cstdlib>
using namespace std;

#include "graphics/Window.h"
#include "graphics/Color.h"
#include "graphics/Point.h"
#include "graphics/Triangle.h"
#include "graphics/Text.h"
#include "graphics/Rectangle.h"
#include "graphics/Line.h"
#include "graphics/Circle.h"
#include "WorldView.h"
#include "Direction.h"
#include <vector>


// The part after the colon is a member initializer list. It sets world and
// rover before the constructor body runs, which is the only way to set a
// reference member.
WorldView::WorldView(World& theWorld, Rover& theRover)
    : world(theWorld), rover(theRover) {
}

void WorldView::setMissionInfo(string command, int current, int total) {
    currentCommands = command;
    currentMission = current; 
    totalMissions = total; 
}

void WorldView::setNextIndex(int index) {
    nextIndex = index;
}

void WorldView::currentBatteryText(int battery) {
    currentBattery = battery;
}

void WorldView::currentXandY(int x, int y) {
    currentX = x;
    currentY = y; 
}

void WorldView::setLastResult(string result) {
    lastResult = result;
}

void WorldView::addToPath(Location loc) {
    path.push_back(loc);
}

void WorldView::clearPath() {
    path.clear();
}

Location WorldView::pixelToCell(Point p) {
    int col = (p.x - gridX) / cellSize;
    int row = (p.y - gridY) / cellSize;
    return Location(col,row);
}

void WorldView::setGoal(Location g) {
    goal = g; 
    hasGoal = true;
}


void WorldView::draw(Window& window) {
    // TODO: draw everything. Replace ALL of the code below with your own.
    //
    // PLACEHOLDER: a triangle wanders randomly around the window so you can
    // see the program is running.

    //////// PANEL
    Rectangle panel(Point(630,20), window.getWidth() - 650, window.getHeight() - 40, Color::DarkGray); //-40 so its an even gap between the window.
    panel.draw(window);
    Text title("Mission " + to_string(currentMission) + " of " + to_string(totalMissions),Point(645, 35), Color::Orange, 3); // to_string turns a number into text
    title.draw(window);
    Text currentMission(currentCommands, Point(645,80), Color::White, 2); // down 45
    currentMission.draw(window);
    Text nextLine("Next: " + string(1, currentCommands[nextIndex]),Point(645,125),Color::White,2);
    nextLine.draw(window);
    Text batteryText("Battery: " + to_string(currentBattery) + " / " + "40", Point(645,200),Color::White, 2);
    batteryText.draw(window);
    double barX = 645; 
    double barY = 250; 
    double barWidth = 300; 
    double barHeight = 20; 
    double maxBattery = 40; 

    double fraction = (double)rover.getBattery() / maxBattery;
    double filledWidth = barWidth * fraction;

    Rectangle barBack(Point(barX,barY), barWidth, barHeight,Color::LightGray);
    barBack.draw(window);
    Rectangle barFill(Point(barX,barY), filledWidth,barHeight,Color::Green);
    barFill.draw(window);

    Text coordinatesText("Position: " + rover.getLocation().toString(), Point(645,300),Color::White,2);
    coordinatesText.draw(window);
    Text headingText("Heading: " + rover.getHeading(), Point(850,300),Color::White,2);
    headingText.draw(window);
    Text lastCommand("Last command: ", Point(645,400),Color::LightGray, 2);
    lastCommand.draw(window);
    Text commandSorR(lastResult,Point(645,435),Color::White,2);
    commandSorR.draw(window);
    Text space("Space: run the next command", Point(645,500),Color::Yellow,2);
    space.draw(window);
    Text enter("enter: run the rest", Point(645,525),Color::Yellow,2);
    enter.draw(window);
    Text escape("Escape: quit",Point(645,900),Color::LightGray,2);
    escape.draw(window);
    string goalString;
    if(hasGoal) {
        goalString = "Goal: " + goal.toString();
    }
    else {
        goalString = "Goal: click a cell to set it";
    }
    Text goalText(goalString, Point(645,160),Color::Red,2);
    goalText.draw(window);

    ///////// GRID
    gridX = 20;  //starts at 20 pixels from the left
    gridY = 20;  // and 20 pixels from the top 
    double gridAreaW = 590; // how much room the grid gets across
    double gridAreaH = 600; // how much room it gets down

    // How big each square is, so the whole map fits
    double cellW = gridAreaW / world.getWidth();
    double cellH = gridAreaH / world.getHeight();
    if (cellW < cellH) {
        cellSize = cellW;
    }
    else {
        cellSize = cellH;
    }

    for (int row = 0; row < world.getHeight(); row++) {
        for(int col = 0; col < world.getWidth(); col++) {
            double px = gridX + col * cellSize; //left edge of this square
            double py = gridY + row * cellSize; //top edge of this square
            
            char cell = world.getCell(Location(col,row));
            Color c = Color::LightGray;
            switch(cell) {
                case '.': c = Color::Orange; break;
                case '#': c = Color::Brown; break;
                case '~': c = Color::Yellow; break;
                case '*': c = Color::Orange; break; 
                case 'C': c = Color::Yellow; break;
            }

            Rectangle square(Point(px,py), cellSize - 1,cellSize - 1,c);
            square.draw(window);
            
            if (cell == 'C') {
                Text label("C", Point(px + cellSize / 3, py + cellSize / 3),Color::Black, 2);
                label.draw(window);
            }
        }
    }
    
    //goal circle
    if (hasGoal) {
        double gx = gridX + goal.getX() * cellSize +cellSize / 2;
        double gy = gridY + goal.getY() * cellSize + cellSize / 2;
        Circle goalCircle(Point(gx,gy), cellSize * 0.4, Color::Red);
        Circle ring(Point(gx,gy), cellSize * 0.35,Color::Transparent);
        goalCircle.draw(window);
        ring.draw(window);

    }

    ///the Line for the rover
    for (int i = 1; i < path.size(); i++) { //draws lines
        double x1 = gridX + path[i-1].getX() * cellSize + cellSize / 2; // center of previous cell 
        double y1 = gridY + path[i-1].getY() * cellSize + cellSize / 2; 
        double x2 = gridX + path[i].getX() * cellSize + cellSize / 2; // center of current cell
        double y2 = gridY + path[i].getY() * cellSize + cellSize / 2; // 
        Line segment(Point(x1,y1),Point(x2,y2), Color::White);
        segment.draw(window);
    }

    //the triangle or rover
    Location loc = rover.getLocation(); //current location
    double cx = gridX + loc.getX() * cellSize + cellSize / 2; //Turn that square into a screen spot
    double cy = gridY + loc.getY() * cellSize + cellSize / 2;

    const double PI = 3.14159; 
    double angle = 0; // no turn so 0 radians
    string h = rover.getHeading();

    if (h == "SOUTH") {
        angle = PI / 2; //pi/2 quarter turn
    }
    if (h == "WEST") {
        angle = PI; //pi half turn
    }
    if (h == "NORTH") {
        angle = -PI / 2; // quarter turn the other way
    }

    double size = cellSize * 0.4;
    
    //drawing the rover
    //The tip: start at the center, then move "size " pixels in the direction it faces
    // cos(angle) = how far across, sin(angle) = how far down
    Point nose(cx + cos(angle) * size, cy + sin(angle) * size);
    //back corner1: same idea, but turned 2.5 one way from the tip
    Point backLeft(cx + cos(angle +2.5) * size,cy + sin(angle + 2.5) * size);
    // back corner2: Turned 2.5 the other way from the tip
    Point backRight(cx + cos(angle -2.5) * size,cy + sin(angle -2.5) * size);

    Triangle roverShape(nose,backLeft,backRight, Color::Cyan);
    roverShape.draw(window);

    
}
