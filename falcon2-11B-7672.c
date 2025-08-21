//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: Alan Turing
#include <stdio.h>

// Function to move the robot forward by distance 'distance' at speed'speed' for time 'time'
void moveForward(int distance, int speed, int time) {
    int steps = distance / speed;
    int i;
    
    for (i = 0; i < steps; i++) {
        printf("Forward\n");
        sleep(time);
    }
}

// Function to move the robot backward by distance 'distance' at speed'speed' for time 'time'
void moveBackward(int distance, int speed, int time) {
    int steps = distance / speed;
    int i;
    
    for (i = 0; i < steps; i++) {
        printf("Backward\n");
        sleep(time);
    }
}

// Function to move the robot left by distance 'distance' at speed'speed' for time 'time'
void moveLeft(int distance, int speed, int time) {
    int steps = distance / speed;
    int i;
    
    for (i = 0; i < steps; i++) {
        printf("Left\n");
        sleep(time);
    }
}

// Function to move the robot right by distance 'distance' at speed'speed' for time 'time'
void moveRight(int distance, int speed, int time) {
    int steps = distance / speed;
    int i;
    
    for (i = 0; i < steps; i++) {
        printf("Right\n");
        sleep(time);
    }
}

int main() {
    int distance, speed, time;
    
    printf("Enter distance: ");
    scanf("%d", &distance);
    
    printf("Enter speed: ");
    scanf("%d", &speed);
    
    printf("Enter time: ");
    scanf("%d", &time);
    
    moveRobot(distance, speed, time);
    
    printf("Robot movement control\n");
    
    return 0;
}

void moveRobot(int distance, int speed, int time) {
    int direction;
    
    printf("Enter direction (F/B/L/R): ");
    scanf(" %c", &direction);
    
    switch (direction) {
        case 'F':
            moveForward(distance, speed, time);
            break;
        case 'B':
            moveBackward(distance, speed, time);
            break;
        case 'L':
            moveLeft(distance, speed, time);
            break;
        case 'R':
            moveRight(distance, speed, time);
            break;
        default:
            printf("Invalid direction\n");
            break;
    }
}