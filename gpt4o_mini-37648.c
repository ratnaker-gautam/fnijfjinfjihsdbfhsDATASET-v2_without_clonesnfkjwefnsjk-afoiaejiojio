//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 3

typedef struct {
    char name[50];
    int haunted; // 1 for haunted, 0 for not haunted
    char items[MAX_ITEMS][20];
} Room;

Room hauntedHouse[MAX_ROOMS];

void initializeRooms() {
    // Initializing rooms with names and haunted status
    strcpy(hauntedHouse[0].name, "Living Room");
    hauntedHouse[0].haunted = 1; // Haunted
    strcpy(hauntedHouse[0].items[0], "Candle");
    strcpy(hauntedHouse[0].items[1], "Old Photo");
    strcpy(hauntedHouse[0].items[2], "Ghost Book");

    strcpy(hauntedHouse[1].name, "Kitchen");
    hauntedHouse[1].haunted = 0; // Not haunted
    strcpy(hauntedHouse[1].items[0], "Knife");
    strcpy(hauntedHouse[1].items[1], "Frying Pan");
    strcpy(hauntedHouse[1].items[2], "Moldy Bread");

    strcpy(hauntedHouse[2].name, "Bedroom");
    hauntedHouse[2].haunted = 1; // Haunted
    strcpy(hauntedHouse[2].items[0], "Locket");
    strcpy(hauntedHouse[2].items[1], "Bed Sheet");
    strcpy(hauntedHouse[2].items[2], "Dust Bunny");

    strcpy(hauntedHouse[3].name, "Basement");
    hauntedHouse[3].haunted = 1; // Haunted
    strcpy(hauntedHouse[3].items[0], "Chains");
    strcpy(hauntedHouse[3].items[1], "Well Bucket");
    strcpy(hauntedHouse[3].items[2], "Old Chest");

    strcpy(hauntedHouse[4].name, "Attic");
    hauntedHouse[4].haunted = 0; // Not haunted
    strcpy(hauntedHouse[4].items[0], "Cobweb");
    strcpy(hauntedHouse[4].items[1], "Old Lamp");
    strcpy(hauntedHouse[4].items[2], "Zombies Magazine");
}

void displayRoom(int roomIndex) {
    printf("You enter the %s.\n", hauntedHouse[roomIndex].name);
    if (hauntedHouse[roomIndex].haunted) {
        printf("It's really spooky here! You feel a chill in the air...\n");
    } else {
        printf("It's quiet and peaceful here.\n");
    }
    printf("Items found in this room:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("- %s\n", hauntedHouse[roomIndex].items[i]);
    }
}

int main() {
    int roomIndex = 0;
    char choice[10];

    // Seed random number generator
    srand(time(NULL));
    initializeRooms();

    printf("Welcome to the Haunted House Simulator!\n");
    printf("You are standing in the entrance. Choose a room to explore:\n");

    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("[%d] %s\n", i + 1, hauntedHouse[i].name);
    }

    while (1) {
        printf("Enter the room number (1-%d) or 'q' to quit: ", MAX_ROOMS);
        scanf("%s", choice);

        if (strcmp(choice, "q") == 0) {
            printf("Thank you for playing! Goodbye!\n");
            break;
        }

        roomIndex = atoi(choice) - 1;

        if (roomIndex < 0 || roomIndex >= MAX_ROOMS) {
            printf("Invalid room number! Please try again.\n");
            continue;
        }

        displayRoom(roomIndex);
        printf("\n");
        
        // Random haunting event
        if (hauntedHouse[roomIndex].haunted && rand() % 100 < 50) { // 50% chance of a haunting event
            printf("A ghost suddenly appears and scares you!\n");
        } else if (hauntedHouse[roomIndex].haunted) {
            printf("You feel like something is watching you...\n");
        }
    }

    return 0;
}