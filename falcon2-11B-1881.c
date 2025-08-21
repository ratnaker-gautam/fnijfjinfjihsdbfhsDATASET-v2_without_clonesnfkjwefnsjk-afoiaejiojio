//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: relaxed
#include <stdio.h>

// Function to move the drone in the X direction
void moveX(int x) {
    printf("Moving drone in the X direction by %d\n", x);
}

// Function to move the drone in the Y direction
void moveY(int y) {
    printf("Moving drone in the Y direction by %d\n", y);
}

// Function to move the drone up
void moveUp(int up) {
    printf("Moving drone up by %d\n", up);
}

// Function to move the drone down
void moveDown(int down) {
    printf("Moving drone down by %d\n", down);
}

// Function to move the drone left
void moveLeft(int left) {
    printf("Moving drone left by %d\n", left);
}

// Function to move the drone right
void moveRight(int right) {
    printf("Moving drone right by %d\n", right);
}

// Main function
int main() {
    // Move the drone in the X direction by 10 units
    moveX(10);

    // Move the drone in the Y direction by 5 units
    moveY(5);

    // Move the drone up by 20 units
    moveUp(20);

    // Move the drone down by 10 units
    moveDown(10);

    // Move the drone left by 15 units
    moveLeft(15);

    // Move the drone right by 5 units
    moveRight(5);

    return 0;
}