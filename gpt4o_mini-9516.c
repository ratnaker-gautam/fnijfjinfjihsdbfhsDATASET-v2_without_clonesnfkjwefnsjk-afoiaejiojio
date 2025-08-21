//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef enum {
    NORTH,
    EAST,
    SOUTH,
    WEST
} Direction;

typedef struct {
    int x;
    int y;
    Direction dir;
} Robot;

void initializeRobot(Robot *robot, int startX, int startY) {
    robot->x = startX;
    robot->y = startY;
    robot->dir = NORTH;
}

void turnLeft(Robot *robot) {
    robot->dir = (robot->dir + 3) % 4; // Rotate left
}

void turnRight(Robot *robot) {
    robot->dir = (robot->dir + 1) % 4; // Rotate right
}

void moveForward(Robot *robot) {
    switch (robot->dir) {
        case NORTH: robot->y += 1; break;
        case EAST:  robot->x += 1; break;
        case SOUTH: robot->y -= 1; break;
        case WEST:  robot->x -= 1; break;
    }
}

void reportPosition(const Robot *robot) {
    const char *directions[] = { "North", "East", "South", "West" };
    printf("The shrewd detective robot is at (%d, %d) facing %s.\n", 
           robot->x, robot->y, directions[robot->dir]);
}

void followClue(Robot *robot, const char *clue) {
    printf("Following the clue: \"%s\"\n", clue);
    for (int i = 0; i < 5; i++) { // Move 5 steps forward
        moveForward(robot);
        reportPosition(robot);
        sleep(1); // Simulate some time delay for each movement
    }
}

void deduceAllMoves(Robot *robot) {
    turnRight(robot);
    printf("Holmes suspects turning right...\n");
    reportPosition(robot);

    moveForward(robot);
    reportPosition(robot);

    turnLeft(robot);
    printf("A moment of reflection leads Holmes to turn left...\n");
    reportPosition(robot);

    moveForward(robot);
    reportPosition(robot);

    turnLeft(robot); // Turn to face the opposite
    printf("The diabolical path ahead requires another left turn...\n");
    reportPosition(robot);
    
    moveForward(robot);
    reportPosition(robot);
}

int main() {
    Robot detective;
    initializeRobot(&detective, 0, 0);
    
    printf("In the fog-laden streets of London, residing in Baker Street...\n");
    reportPosition(&detective);

    followClue(&detective, "A mysterious footprint!");

    deduceAllMoves(&detective);

    printf("The investigation leads to a baffling conclusion...\n");
    reportPosition(&detective);
    
    printf("End of the case for this episode of Sherlock's robotic adventures.\n");
    return 0;
}