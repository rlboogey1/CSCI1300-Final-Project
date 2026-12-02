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
#include "WorldView.h"
#include "Direction.h"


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


void WorldView::draw(Window& window) {
    // TODO: draw everything. Replace ALL of the code below with your own.
    //
    // PLACEHOLDER: a triangle wanders randomly around the window so you can
    // see the program is running.

    //move the triangle a little bit eaech frame 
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

}

