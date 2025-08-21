//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265
#define MAX_STEPS 10
#define MOVEMENT_DELAY 100000 // in microseconds

typedef struct {
    double x;
    double y;
} Position;

void displayArtisticMovement(Position *pos) {
    printf("Current Position: (%.2f, %.2f)\n", pos->x, pos->y);
    printf("  *         \n");
    printf("    *       \n");
    printf("      *     \n");
    printf("        *   \n");
    printf("          * \n");
    printf("            *\n");
    printf("     *       \n");
    printf("   *         \n");
    printf("       *     \n");
    printf("         *   \n");
    printf("           * \n");
    printf("\n");
}

void moveRobot(Position *pos, double angle, double distance) {
    double angleInRadians = angle * (PI / 180.0);
    pos->x += distance * cos(angleInRadians);
    pos->y += distance * sin(angleInRadians);
    displayArtisticMovement(pos);
    usleep(MOVEMENT_DELAY);
}

void circularPath(Position *pos, double radius) {
    for (int i = 0; i < MAX_STEPS; i++) {
        double angle = (360.0 / MAX_STEPS) * i;
        moveRobot(pos, angle, radius);
    }
}

void zigzagPath(Position *pos, double distance, int steps) {
    for (int i = 0; i < steps; i++) {
        moveRobot(pos, (i % 2 == 0) ? 45 : 135, distance);
    }
}

void randomMovement(Position *pos, double maxDistance) {
    srand(time(NULL));
    for (int i = 0; i < MAX_STEPS; i++) {
        double randomAngle = (rand() % 360);
        double randomDistance = (rand() % (int)maxDistance + 1);
        moveRobot(pos, randomAngle, randomDistance);
    }
}

int main() {
    Position robotPosition = {0.0, 0.0};
    
    printf("Artistic Robot Movement Control\n");
    printf("-------------------------------\n");
    
    // Move in a circular path
    printf("Moving in Circular Path:\n");
    circularPath(&robotPosition, 1.0);
    
    // Reset position
    robotPosition.x = 0.0;
    robotPosition.y = 0.0;
    
    // Move in a zigzag pattern
    printf("Moving in Zigzag Path:\n");
    zigzagPath(&robotPosition, 0.5, 10);
    
    // Reset position
    robotPosition.x = 0.0;
    robotPosition.y = 0.0;
    
    // Move in random patterns
    printf("Moving in Random Pattern:\n");
    randomMovement(&robotPosition, 3.0);
    
    printf("Final Position: (%.2f, %.2f)\n", robotPosition.x, robotPosition.y);
    printf("-------------------------------\n");
    printf("Artistic Movement Completed!\n");

    return 0;
}