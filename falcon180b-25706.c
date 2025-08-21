//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void initialize();
void move_forward();
void turn_left();
void turn_right();
void takeoff();
void land();
void emergency_stop();

int main() {
    initialize();
    move_forward();
    turn_left();
    turn_right();
    takeoff();
    fly();
    land();
    emergency_stop();
    return 0;
}

void initialize() {
    printf("Initializing drone...\n");
    sleep(2);
}

void move_forward() {
    printf("Moving forward...\n");
    sleep(2);
}

void turn_left() {
    printf("Turning left...\n");
    sleep(2);
}

void turn_right() {
    printf("Turning right...\n");
    sleep(2);
}

void takeoff() {
    printf("Taking off...\n");
    sleep(2);
}

void land() {
    printf("Landing...\n");
    sleep(2);
}

void emergency_stop() {
    printf("Emergency stop!\n");
    sleep(2);
}

void fly() {
    int choice;
    printf("Enter your choice:\n");
    printf("1. Move forward\n");
    printf("2. Turn left\n");
    printf("3. Turn right\n");
    scanf("%d", &choice);
    switch(choice) {
        case 1:
            move_forward();
            break;
        case 2:
            turn_left();
            break;
        case 3:
            turn_right();
            break;
        default:
            printf("Invalid choice!\n");
            break;
    }
}