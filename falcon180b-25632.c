//Falcon-180B DATASET v1.0 Category: Text-Based Adventure Game ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void startGame();
void displayRoom(int);
void move(int, int);
void checkWin();

int main() {
    int choice, currentRoom = 0;

    srand(time(NULL)); // Seed the random number generator with the current time

    startGame();

    return 0;
}

void startGame() {
    printf("Welcome to the Text-Based Adventure Game!\n");
    printf("You are in room 1. Use the arrow keys to move around.\n");
    printf("Press 'q' to quit the game.\n");
}

void displayRoom(int roomNumber) {
    switch(roomNumber) {
        case 1:
            printf("You are in a small room with a door to the east.\n");
            break;
        case 2:
            printf("You are in a large room with doors to the north and south.\n");
            break;
        case 3:
            printf("You are in a dark room with a door to the west.\n");
            break;
        default:
            printf("Invalid room number.\n");
            break;
    }
}

void move(int direction, int currentRoom) {
    int newRoom;

    switch(direction) {
        case 'w':
            newRoom = (currentRoom - 1 + 3) % 3 + 1;
            break;
        case's':
            newRoom = (currentRoom + 1) % 3 + 1;
            break;
        case 'e':
            newRoom = (currentRoom + 2) % 3 + 1;
            break;
        case 'q':
            printf("Thanks for playing!\n");
            exit(0);
        default:
            printf("Invalid direction.\n");
            return;
    }

    if(newRoom == 3) {
        checkWin();
    } else {
        currentRoom = newRoom;
    }
}

void checkWin() {
    printf("Congratulations! You have won the game!\n");
    exit(0);
}