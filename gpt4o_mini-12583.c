//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TREASURES 5
#define MAX_PITS 3
#define MAX_ROOMS 4

typedef struct {
    int number;
    int treasure;
} Room;

void initializeRooms(Room rooms[]);
void exploreCave(Room rooms[]);
void displayRoomInfo(Room room);
int chooseRoom();
int randomTreasure();
int randomPit();

int main() {
    srand(time(NULL));  // Seed the random number generator

    Room rooms[MAX_ROOMS];
    initializeRooms(rooms);
    exploreCave(rooms);
    
    return 0;
}

void initializeRooms(Room rooms[]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].number = i + 1;
        rooms[i].treasure = randomTreasure();
    }
}

void exploreCave(Room rooms[]) {
    int choice;
    int totalTreasure = 0;
    int pitfallsEncountered = 0;
    
    printf("Welcome to the Cave of Wonders!\n\n");

    while (1) {
        printf("You are in a dark cave with several rooms.\n");
        printf("Choose a room to explore (1-%d) or enter 0 to exit: ", MAX_ROOMS);
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Exiting the cave. You collected a total of %d treasures!\n", totalTreasure);
            break;
        } else if (choice < 1 || choice > MAX_ROOMS) {
            printf("Invalid choice! Please choose a room between 1 and %d.\n", MAX_ROOMS);
            continue;
        }

        displayRoomInfo(rooms[choice - 1]);
        checkEvent(rooms[choice - 1].treasure, &totalTreasure, &pitfallsEncountered);

        if (pitfallsEncountered >= MAX_PITS) {
            printf("You fell into too many pits! Game Over!\n");
            break;
        }
    }
}

void displayRoomInfo(Room room) {
    printf("You enter room %d.\n", room.number);
}

int randomTreasure() {
    return rand() % 3;  // Random treasure from 0 to 2
}

int randomPit() {
    return rand() % 2;  // Random pit presence (0: none, 1: pit)
}

void checkEvent(int treasureCount, int *totalTreasure, int *pitfallsEncountered) {
    if (treasureCount > 0) {
        printf("You found %d piece(s) of treasure!\n", treasureCount);
        *totalTreasure += treasureCount;
    } else {
        if (randomPit()) {
            printf("Oh no! You fell into a pit!\n");
            (*pitfallsEncountered)++;
            printf("Pitfalls encountered: %d\n", *pitfallsEncountered);
        } else {
            printf("This room is empty. Nothing to find...\n");
        }
    }
}