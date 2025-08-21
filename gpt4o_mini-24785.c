//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_TREASURES 5

typedef struct {
    int id;
    int isTreasure;
    int isTrap;
} Room;

void initializeRooms(Room rooms[], int numRooms) {
    for (int i = 0; i < numRooms; i++) {
        rooms[i].id = i + 1;
        rooms[i].isTreasure = (rand() % 5 == 0) ? 1 : 0; // 20% chance for treasures
        rooms[i].isTrap = (rand() % 5 == 0) ? 1 : 0; // 20% chance for traps
    }
}

void printRoomStatus(Room room) {
    printf("You have entered Room %d.\n", room.id);
    if (room.isTreasure) {
        printf("You found a treasure!\n");
    }
    if (room.isTrap) {
        printf("Oh no! It's a trap! You've been hurt!\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness
    Room rooms[MAX_ROOMS];
    int currentRoom = 0;
    int treasuresCollected = 0;
    int health = 100;

    initializeRooms(rooms, MAX_ROOMS);

    printf("Welcome to the Dungeon Adventure!\n");
    printf("Your goal is to collect treasures while avoiding traps.\n");

    while (currentRoom < MAX_ROOMS && health > 0) {
        printRoomStatus(rooms[currentRoom]);

        if (rooms[currentRoom].isTreasure) {
            treasuresCollected++;
            printf("Treasures collected: %d\n", treasuresCollected);
            rooms[currentRoom].isTreasure = 0; // Treasure can only be collected once
        }

        if (rooms[currentRoom].isTrap) {
            health -= 20;
            printf("Your health is now %d.\n", health);
            if (health <= 0) {
                printf("You have died! Game over!\n");
                break;
            }
            rooms[currentRoom].isTrap = 0; // Trap can only affect player once
        }

        printf("You can move to the next room. Press Enter to continue...\n");
        getchar(); // Wait for user input to proceed
        currentRoom++;
    }

    if (currentRoom == MAX_ROOMS) {
        printf("You've explored the entire dungeon!\n");
        printf("Total treasures collected: %d\n", treasuresCollected);
    }

    printf("Thank you for playing!\n");
    return 0;
}