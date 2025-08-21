//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int currentRoom = rand() % 10;
    int playerX = 0;
    int playerY = 0;

    while (1) {
        system("clear"); // Clear the console

        printf("\nYou are in room %d.\n", currentRoom);

        if (currentRoom == 1) {
            printf("There is a door to your left.\n");
            if (playerX > 0 && rand() % 2 == 0) {
                currentRoom = 2;
                playerX--;
            }
        } else if (currentRoom == 2) {
            printf("There is a door to your right.\n");
            if (playerX < 9 && rand() % 2 == 0) {
                currentRoom = 1;
                playerX++;
            }
        } else if (currentRoom == 3) {
            printf("There is a door in front of you.\n");
            if (playerY > 0 && rand() % 2 == 0) {
                currentRoom = 4;
                playerY--;
            }
        } else if (currentRoom == 4) {
            printf("There is a door behind you.\n");
            if (playerY < 9 && rand() % 2 == 0) {
                currentRoom = 3;
                playerY++;
            }
        } else if (currentRoom == 5) {
            printf("You see a staircase going up.\n");
            if (playerY > 0 && rand() % 2 == 0) {
                currentRoom = 6;
                playerY--;
            }
        } else if (currentRoom == 6) {
            printf("You see a staircase going down.\n");
            if (playerY < 9 && rand() % 2 == 0) {
                currentRoom = 5;
                playerY++;
            }
        } else if (currentRoom == 7) {
            printf("The room is filled with fog.\n");
            if (rand() % 2 == 0) {
                currentRoom = 8;
            }
        } else if (currentRoom == 8) {
            printf("You hear strange noises coming from the walls.\n");
            if (rand() % 2 == 0) {
                currentRoom = 7;
            }
        } else if (currentRoom == 9) {
            printf("You feel a cold breeze on your face.\n");
        }

        if (currentRoom == 9) {
            printf("You have reached the end of the haunted house.\n");
            break;
        }
    }

    return 0;
}