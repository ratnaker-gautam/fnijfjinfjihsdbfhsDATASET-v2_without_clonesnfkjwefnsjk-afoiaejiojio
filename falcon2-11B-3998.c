//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL)); // seed random number generator

    char *rooms[] = {"empty", "corridor", "barracks", "treasure room"};
    int roomCount = sizeof(rooms) / sizeof(char *);

    char *stairs[] = {"up", "down"};
    int stairsCount = sizeof(stairs) / sizeof(char *);

    int playerX = 1;
    int playerY = 1;

    char *currentRoom = rooms[rand() % roomCount];

    while (1) {
        printf("%s\n", currentRoom);

        // handle player movement
        if (getchar() == 'w') {
            if (playerY > 1) {
                playerY--;
            }
        } else if (getchar() == 'a') {
            if (playerX > 1) {
                playerX--;
            }
        } else if (getchar() =='s') {
            if (playerY < roomCount) {
                playerY++;
            }
        } else if (getchar() == 'd') {
            if (playerX < roomCount) {
                playerX++;
            }
        }

        // handle player interaction
        char action = getchar();
        if (action == 'i') {
            int random = rand() % stairsCount;
            printf("You find a %s.\n", stairs[random]);
            currentRoom = stairs[random];
        }

        // update player position
        char *nextRoom = rooms[rand() % roomCount];
        if (strcmp(currentRoom, nextRoom)!= 0) {
            printf("You enter %s.\n", nextRoom);
            currentRoom = nextRoom;
        }

        // handle player death
        if (strcmp(currentRoom, "barracks") == 0) {
            printf("A guard attacks you!\n");
            exit(1);
        }
    }
}