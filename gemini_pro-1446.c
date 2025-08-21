//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: Romeo and Juliet
#include <stdio.h>

// Romeo and Juliet style C Robot movement control example program

// Declare the Romeo and Juliet robots
struct Robot {
    int x;
    int y;
    int direction; // 0 = north, 1 = east, 2 = south, 3 = west
};

struct Robot romeo;
struct Robot juliet;

// Initialize the Romeo and Juliet robots
void initializeRobots() {
    romeo.x = 0;
    romeo.y = 0;
    romeo.direction = 0;

    juliet.x = 10;
    juliet.y = 10;
    juliet.direction = 2;
}

// Move Romeo forward
void moveRomeoForward() {
    switch (romeo.direction) {
        case 0:
            romeo.y++;
            break;
        case 1:
            romeo.x++;
            break;
        case 2:
            romeo.y--;
            break;
        case 3:
            romeo.x--;
            break;
    }
}

// Move Juliet forward
void moveJulietForward() {
    switch (juliet.direction) {
        case 0:
            juliet.y++;
            break;
        case 1:
            juliet.x++;
            break;
        case 2:
            juliet.y--;
            break;
        case 3:
            juliet.x--;
            break;
    }
}

// Turn Romeo left
void turnRomeoLeft() {
    romeo.direction = (romeo.direction + 1) % 4;
}

// Turn Juliet left
void turnJulietLeft() {
    juliet.direction = (juliet.direction + 1) % 4;
}

// Turn Romeo right
void turnRomeoRight() {
    romeo.direction = (romeo.direction - 1 + 4) % 4;
}

// Turn Juliet right
void turnJulietRight() {
    juliet.direction = (juliet.direction - 1 + 4) % 4;
}

// Print the positions of Romeo and Juliet
void printPositions() {
    printf("Romeo: (%d, %d)\n", romeo.x, romeo.y);
    printf("Juliet: (%d, %d)\n", juliet.x, juliet.y);
}

// Main function
int main() {
    // Initialize the robots
    initializeRobots();

    // Move Romeo forward 10 times
    for (int i = 0; i < 10; i++) {
        moveRomeoForward();
    }

    // Turn Romeo left
    turnRomeoLeft();

    // Move Romeo forward 5 times
    for (int i = 0; i < 5; i++) {
        moveRomeoForward();
    }

    // Turn Romeo right
    turnRomeoRight();

    // Move Romeo forward 10 times
    for (int i = 0; i < 10; i++) {
        moveRomeoForward();
    }

    // Print the positions of Romeo and Juliet
    printPositions();

    return 0;
}