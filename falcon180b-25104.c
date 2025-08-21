//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define robot movement functions
void move_forward();
void turn_left();
void turn_right();
void move_backward();

// Define robot position and orientation
int x, y;
int orientation;

// Define robot movement speed and turn rate
int speed;
int turn_rate;

// Initialize robot position and orientation
void init_robot() {
    x = 0;
    y = 0;
    orientation = 0;
}

// Set robot movement speed and turn rate
void set_speed_and_turn_rate(int s, int t) {
    speed = s;
    turn_rate = t;
}

// Move robot forward
void move_forward() {
    printf("Moving forward...\n");
    x += speed;
}

// Turn robot left
void turn_left() {
    printf("Turning left...\n");
    orientation -= turn_rate;
}

// Turn robot right
void turn_right() {
    printf("Turning right...\n");
    orientation += turn_rate;
}

// Move robot backward
void move_backward() {
    printf("Moving backward...\n");
    x -= speed;
}

// Main function
int main() {
    // Initialize random seed
    srand(time(NULL));

    // Initialize robot position and orientation
    init_robot();

    // Set robot movement speed and turn rate
    set_speed_and_turn_rate(10, 90);

    // Move robot forward
    move_forward();

    // Turn robot left
    turn_left();

    // Move robot forward again
    move_forward();

    // Turn robot right
    turn_right();

    // Move robot backward
    move_backward();

    // Turn robot left again
    turn_left();

    // Move robot forward one last time
    move_forward();

    // Print final robot position and orientation
    printf("Final position: (%d, %d)\n", x, y);
    printf("Final orientation: %d degrees\n", orientation);

    return 0;
}