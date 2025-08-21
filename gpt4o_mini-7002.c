//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void takeOff() {
    printf("🛩️ Taking off! Watch out, pigeons!\n");
    sleep(2);
}

void land() {
    printf("🛬 Landing... Please land your hopes and dreams!\n");
    sleep(2);
    printf("📍 Drone successfully landed. Note to self: avoid landing on Uncle Joe's head next time.\n");
}

void moveForward() {
    printf("➡️ Moving forward like a determined toddler!\n");
    sleep(1);
}

void moveBackward() {
    printf("⬅️ Moving backward... trying to find where I left my keys...\n");
    sleep(1);
}

void turnLeft() {
    printf("🔄 Turning left! Look, mom, no hands!\n");
    sleep(1);
}

void turnRight() {
    printf("🔄 Turning right! I'm like a confused GPS!\n");
    sleep(1);
}

void hover() {
    printf("⏱️ Hovering in place. Just like me in awkward social situations...\n");
    sleep(1);
}

void doSomersault() {
    printf("🤸 Doing a somersault! Woohoo! Good luck finding me upside down!\n");
    sleep(2);
}

void droneHelp() {
    printf("🕹️ Drone Command Center 🕹️\n");
    printf("Press 'w' to move forward.\n");
    printf("Press 's' to move backward.\n");
    printf("Press 'a' to turn left.\n");
    printf("Press 'd' to turn right.\n");
    printf("Press 'h' to hover in place.\n");
    printf("Press 't' to take off.\n");
    printf("Press 'l' to land.\n");
    printf("Press 'o' to perform a somersault.\n");
    printf("Press 'q' for pizza! (just kidding, it’ll quit)\n");
}

int main() {
    char command;

    printf("Welcome to the Drone Simulator! (Because why not?)\n");
    droneHelp();

    while (1) {
        printf("Enter command: ");
        command = getchar();
        getchar();  // Clear the newline character from the input buffer

        switch (command) {
            case 'w':
                moveForward();
                break;
            case 's':
                moveBackward();
                break;
            case 'a':
                turnLeft();
                break;
            case 'd':
                turnRight();
                break;
            case 'h':
                hover();
                break;
            case 't':
                takeOff();
                break;
            case 'l':
                land();
                break;
            case 'o':
                doSomersault();
                break;
            case 'q':
                printf("📅 Quitting... Until next time!\n");
                exit(0);
                break;
            default:
                printf("🤔 Unrecognized command! Did you type that with your elbows?\n");
                break;
        }
    }

    return 0;
}