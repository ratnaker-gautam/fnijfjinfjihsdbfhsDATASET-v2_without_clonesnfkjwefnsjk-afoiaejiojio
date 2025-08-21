//Code Llama-13B DATASET v1.0 Category: Procedural Space Adventure ; Style: complete
// Space Adventure.c

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variables
int x, y, z;
int speed;

// Function prototypes
void move(int x, int y, int z);
void print_position();

int main() {
    // Set initial position
    x = 0;
    y = 0;
    z = 0;

    // Set speed
    speed = 1;

    // Print initial position
    print_position();

    // Move forward
    move(1, 0, 0);

    // Print new position
    print_position();

    // Move backward
    move(-1, 0, 0);

    // Print new position
    print_position();

    // Move left
    move(0, 1, 0);

    // Print new position
    print_position();

    // Move right
    move(0, -1, 0);

    // Print new position
    print_position();

    // Move up
    move(0, 0, 1);

    // Print new position
    print_position();

    // Move down
    move(0, 0, -1);

    // Print new position
    print_position();

    return 0;
}

void move(int x, int y, int z) {
    // Calculate new position
    x += speed * x;
    y += speed * y;
    z += speed * z;

    // Update global variables
    x = x;
    y = y;
    z = z;
}

void print_position() {
    printf("x: %d, y: %d, z: %d\n", x, y, z);
}