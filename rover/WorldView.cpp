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
#include "WorldView.h"

// The part after the colon is a member initializer list. It sets world and
// rover before the constructor body runs, which is the only way to set a
// reference member.
WorldView::WorldView(World& theWorld, Rover& theRover)
    : world(theWorld), rover(theRover) {
}

void WorldView::draw(Window& window) {
    // TODO: draw everything. Replace ALL of the code below with your own.
    //
    // PLACEHOLDER: a triangle wanders randomly around the window so you can
    // see the program is running.

    //move the triangle a little bit eaech frame 

    
}

