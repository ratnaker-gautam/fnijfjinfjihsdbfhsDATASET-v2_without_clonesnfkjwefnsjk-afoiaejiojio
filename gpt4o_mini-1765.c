//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100

void printWelcomeMessage() {
    printf("**********************************\n");
    printf("*        Drone Remote Control     *\n");
    printf("**********************************\n");
    printf("Welcome, grateful pilot! Thank you for choosing our drone to explore the skies. \n");
}

void showControls() {
    printf("\nControls:\n");
    printf("1: Takeoff\n");
    printf("2: Land\n");
    printf("3: Move Up\n");
    printf("4: Move Down\n");
    printf("5: Move Forward\n");
    printf("6: Move Backward\n");
    printf("7: Rotate Left\n");
    printf("8: Rotate Right\n");
    printf("9: Camera On\n");
    printf("0: Camera Off\n");
    printf("q: Quit\n");
    printf("**********************************\n");
}

void takeOff() {
    printf("The drone is taking off! Enjoy the flight!\n");
}

void land() {
    printf("The drone is landing smoothly. Welcome back to Earth!\n");
}

void moveUp() {
    printf("The drone is ascending! Look at it soar!\n");
}

void moveDown() {
    printf("The drone is descending gently. Good control!\n");
}

void moveForward() {
    printf("The drone is moving forward gracefully. Keep pushing!\n");
}

void moveBackward() {
    printf("The drone is moving backward with precision. Wonderful!\n");
}

void rotateLeft() {
    printf("The drone is rotating left. Feel the twist in the air!\n");
}

void rotateRight() {
    printf("The drone is rotating right. Keep it steady!\n");
}

void cameraOn() {
    printf("The camera is now ON! Capture those beautiful moments!\n");
}

void cameraOff() {
    printf("The camera is now OFF. Hope you've got some great shots!\n");
}

void executeCommand(char command) {
    switch (command) {
        case '1':
            takeOff();
            break;
        case '2':
            land();
            break;
        case '3':
            moveUp();
            break;
        case '4':
            moveDown();
            break;
        case '5':
            moveForward();
            break;
        case '6':
            moveBackward();
            break;
        case '7':
            rotateLeft();
            break;
        case '8':
            rotateRight();
            break;
        case '9':
            cameraOn();
            break;
        case '0':
            cameraOff();
            break;
        case 'q':
            printf("Thank you for flying with us! Happy flying!\n");
            break;
        default:
            printf("Invalid command! Please try again.\n");
    }
}

int main() {
    char command[MAX_COMMAND_LENGTH];
    
    printWelcomeMessage();
    showControls();

    while (true) {
        printf("Enter a command: ");
        fgets(command, sizeof(command), stdin);
        
        // Remove new line character from command
        command[strcspn(command, "\n")] = 0;

        if (command[0] == 'q') {
            break; // Exit loop and terminate program
        }

        executeCommand(command[0]);
    }

    return 0;
}