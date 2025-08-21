//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_GHOSTS 5
#define MAX_ROOMS 10
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    int scareLevel;
} Ghost;

typedef struct {
    char description[100];
    Ghost ghosts[MAX_GHOSTS];
    int ghostCount;
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        snprintf(rooms[i].description, sizeof(rooms[i].description), "Room %d: A spooky place full of mystery.", i + 1);
        rooms[i].ghostCount = rand() % MAX_GHOSTS; // Random number of ghosts in each room
        
        for (int j = 0; j < rooms[i].ghostCount; j++) {
            snprintf(rooms[i].ghosts[j].name, sizeof(rooms[i].ghosts[j].name), "Ghost%d", j + 1);
            rooms[i].ghosts[j].scareLevel = rand() % 10 + 1; // Scare level from 1 to 10
        }
    }
}

void enterRoom(int roomNumber) {
    printf("\nEntering %s\n", rooms[roomNumber].description);
    if (rooms[roomNumber].ghostCount == 0) {
        printf("This room is empty. Just a plain room.\n");
    } else {
        printf("You encountered %d ghost(s) in this room!\n", rooms[roomNumber].ghostCount);
        for (int j = 0; j < rooms[roomNumber].ghostCount; j++) {
            printf(" - %s with scare level %d\n", rooms[roomNumber].ghosts[j].name, rooms[roomNumber].ghosts[j].scareLevel);
        }
    }
}

void showMenu() {
    printf("\nHaunted House Simulator\n");
    printf("Choose a room to enter:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf(" %d. %s\n", i + 1, rooms[i].description);
    }
    printf(" 0. Exit the simulator\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    initializeRooms();
    
    int choice = -1;
    while (choice != 0) {
        showMenu();
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        
        if (choice > 0 && choice <= MAX_ROOMS) {
            enterRoom(choice - 1);
        } else if (choice != 0) {
            printf("Invalid choice. Please try again.\n");
        }
    }

    printf("Exiting the Haunted House Simulator. Stay scary!\n");
    return 0;
}