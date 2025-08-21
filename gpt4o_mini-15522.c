//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <termios.h>
#include <fcntl.h>

#define BUFFER_SIZE 256

// Function prototypes
void setupDrone();
void takeoff();
void land();
void moveForward(int distance);
void moveBackward(int distance);
void turnLeft(int angle);
void turnRight(int angle);
void stop();
int getKey();
void cleanup();

// Global variable for drone state
volatile int droneRunning = 1;

// Signal handler to clean up upon program termination
void signalHandler(int signal) {
    droneRunning = 0;
    cleanup();
}

// Setup function for drone communication
void setupDrone() {
    printf("Drone setup complete.\n");
}

// Function to take off drone
void takeoff() {
    printf("Drone is taking off!\n");
    // Simulating actions with sleep
    sleep(2);
}

// Function to land drone
void land() {
    printf("Drone is landing!\n");
    sleep(2);
}

// Function to move drone forward
void moveForward(int distance) {
    printf("Drone moving forward %d meters.\n", distance);
    sleep(1);
}

// Function to move drone backward
void moveBackward(int distance) {
    printf("Drone moving backward %d meters.\n", distance);
    sleep(1);
}

// Function to turn drone left
void turnLeft(int angle) {
    printf("Drone turning left by %d degrees.\n", angle);
    sleep(1);
}

// Function to turn drone right
void turnRight(int angle) {
    printf("Drone turning right by %d degrees.\n", angle);
    sleep(1);
}

// Function to stop the drone
void stop() {
    printf("Drone is stopping.\n");
    sleep(1);
}

// Function to get a key from the terminal
int getKey() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

// Cleanup function to restore terminal settings
void cleanup() {
    printf("\nCleaning up resources...\n");
    printf("Drone control terminated.\n");
}

int main() {
    // Registering signal handler
    signal(SIGINT, signalHandler);
    
    setupDrone();
    printf("Remote Control Console:\n");
    printf("Press 't' to Takeoff\n");
    printf("Press 'l' to Land\n");
    printf("Press 'w' to Move Forward\n");
    printf("Press 's' to Move Backward\n");
    printf("Press 'a' to Turn Left\n");
    printf("Press 'd' to Turn Right\n");
    printf("Press 'x' to Stop\n");
    printf("Press 'q' to Quit\n");

    while (droneRunning) {
        int key = getKey();
        switch (key) {
            case 't':
                takeoff();
                break;
            case 'l':
                land();
                break;
            case 'w':
                moveForward(5);
                break;
            case 's':
                moveBackward(5);
                break;
            case 'a':
                turnLeft(90);
                break;
            case 'd':
                turnRight(90);
                break;
            case 'x':
                stop();
                break;
            case 'q':
                cleanup();
                return 0;
            default:
                printf("Invalid command! Please try again.\n");
                break;
        }
    }

    cleanup();
    return 0;
}