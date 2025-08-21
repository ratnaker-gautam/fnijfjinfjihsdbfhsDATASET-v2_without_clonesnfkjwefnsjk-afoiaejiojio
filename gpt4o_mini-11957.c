//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define COMMAND_SIZE 50
#define RESPONSE_SIZE 100

void printWelcomeMessage() {
    printf("****************************************\n");
    printf("      Welcome to the Happy Drone Control!\n");
    printf("        Let's have some fun flying!\n");
    printf("****************************************\n");
}

void takeOff() {
    printf("🚀 The drone is taking off... Whoosh! 🚀\n");
}

void land() {
    printf("🌏 The drone is landing... Touchdown! 🌏\n");
}

void moveForward() {
    printf("➡️ The drone is moving forward... Zoom! ➡️\n");
}

void moveBackward() {
    printf("⬅️ The drone is moving backward... Woosh! ⬅️\n");
}

void turnLeft() {
    printf("↩️ The drone is turning left... Spin! ↩️\n");
}

void turnRight() {
    printf("↪️ The drone is turning right... Hawkeye! ↪️\n");
}

void displayHelp() {
    printf("Available commands:\n");
    printf("  takeoff   : Make the drone take off\n");
    printf("  land      : Land the drone safely\n");
    printf("  forward    : Move the drone forward\n");
    printf("  backward   : Move the drone backward\n");
    printf("  left      : Turn the drone left\n");
    printf("  right     : Turn the drone right\n");
    printf("  help      : Display this help message\n");
    printf("  exit      : Exit the drone control program\n");
}

int main() {
    char command[COMMAND_SIZE];
    printWelcomeMessage();

    while (1) {
        printf("Enter your command: ");
        fgets(command, COMMAND_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "takeoff") == 0) {
            takeOff();
        } else if (strcmp(command, "land") == 0) {
            land();
        } else if (strcmp(command, "forward") == 0) {
            moveForward();
        } else if (strcmp(command, "backward") == 0) {
            moveBackward();
        } else if (strcmp(command, "left") == 0) {
            turnLeft();
        } else if (strcmp(command, "right") == 0) {
            turnRight();
        } else if (strcmp(command, "help") == 0) {
            displayHelp();
        } else if (strcmp(command, "exit") == 0) {
            printf("👋 Thank you for flying with Happy Drone! Goodbye! 👋\n");
            break;
        } else {
            printf("❓ Unknown command! Type 'help' for a list of commands.\n");
        }
    }

    return 0;
}