//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define ESC 27
#define UP 'w'
#define DOWN 's'
#define LEFT 'a'
#define RIGHT 'd'
#define TAKEOFF 't'
#define LAND 'l'
#define EMERGENCY 'e'

void setupTerminal() {
    struct termios newt;

    tcgetattr(STDIN_FILENO, &newt);
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

void resetTerminal() {
    struct termios oldt;

    tcgetattr(STDIN_FILENO, &oldt);
    oldt.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
}

char getInput() {
    char c;
    read(STDIN_FILENO, &c, 1);  
    return c;
}

void showMenu() {
    printf("--------------- Drone Control Menu ---------------\n");
    printf("Control your drone using the following commands:\n");
    printf("[W] - Move Up\n");
    printf("[S] - Move Down\n");
    printf("[A] - Move Left\n");
    printf("[D] - Move Right\n");
    printf("[T] - Takeoff\n");
    printf("[L] - Land\n");
    printf("[E] - Emergency Stop\n");
    printf("[ESC] - Exit\n");
    printf("---------------------------------------------------\n");
}

void performAction(char command) {
    switch(command) {
        case UP:
            printf("Drone is climbing.\n");
            break;
        case DOWN:
            printf("Drone is descending.\n");
            break;
        case LEFT:
            printf("Drone is moving left.\n");
            break;
        case RIGHT:
            printf("Drone is moving right.\n");
            break;
        case TAKEOFF:
            printf("Drone is taking off!\n");
            break;
        case LAND:
            printf("Drone is landing.\n");
            break;
        case EMERGENCY:
            printf("Emergency! Drone is shutting down!\n");
            break;
        default:
            printf("Invalid command! Please try again.\n");
    }
}

int main() {
    char command;

    setupTerminal();
    showMenu();

    while (1) {
        command = getInput();
        
        if (command == ESC) {
            printf("Exiting Drone Control.\n");
            break;
        }

        performAction(command);
        usleep(500000);  // Adding a small delay for better user experience
    }

    resetTerminal();
    return 0;
}