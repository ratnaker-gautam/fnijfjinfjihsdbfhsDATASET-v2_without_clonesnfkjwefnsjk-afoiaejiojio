//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_CHOICES 3

typedef struct {
    char name[30];
    char description[256];
    int hasGhost;
    int nextRoom[MAX_CHOICES];
} Room;

Room hauntedHouse[MAX_ROOMS];

void initializeRooms() {
    // Room 0: Entrance Hall
    strcpy(hauntedHouse[0].name, "Entrance Hall");
    strcpy(hauntedHouse[0].description, "You stand in a dimly lit entrance hall, dust motes dancing in the air. Eerie whispers echo around.");
    hauntedHouse[0].hasGhost = 1; // Has ghost
    hauntedHouse[0].nextRoom[0] = 1; // Goes to Living Room
    hauntedHouse[0].nextRoom[1] = 2; // Goes to Kitchen
    hauntedHouse[0].nextRoom[2] = 3; // Goes to Basement
    
    // Room 1: Living Room
    strcpy(hauntedHouse[1].name, "Living Room");
    strcpy(hauntedHouse[1].description, "A dusty old sofa sits in the corner. A chill runs through you as you glimpse a shadow.");
    hauntedHouse[1].hasGhost = 0; // No ghost
    hauntedHouse[1].nextRoom[0] = 0; // Goes back to Entrance Hall
    hauntedHouse[1].nextRoom[1] = 3; // Goes to Basement
    hauntedHouse[1].nextRoom[2] = 4; // Goes to Attic
    
    // Room 2: Kitchen
    strcpy(hauntedHouse[2].name, "Kitchen");
    strcpy(hauntedHouse[2].description, "The kitchen is filled with the smell of decay. A knife lies on the floor, bloodstained.");
    hauntedHouse[2].hasGhost = 1; // Has ghost
    hauntedHouse[2].nextRoom[0] = 0; // Goes back to Entrance Hall
    hauntedHouse[2].nextRoom[1] = 4; // Goes to Attic
    hauntedHouse[2].nextRoom[2] = 1; // Goes back to Living Room

    // Room 3: Basement
    strcpy(hauntedHouse[3].name, "Basement");
    strcpy(hauntedHouse[3].description, "Darkness envelops you as you step into the basement. You hear whispers, too close for comfort.");
    hauntedHouse[3].hasGhost = 1; // Has ghost
    hauntedHouse[3].nextRoom[0] = 2; // Goes to Kitchen
    hauntedHouse[3].nextRoom[1] = 1; // Goes to Living Room
    hauntedHouse[3].nextRoom[2] = 4; // Goes to Attic

    // Room 4: Attic
    strcpy(hauntedHouse[4].name, "Attic");
    strcpy(hauntedHouse[4].description, "The attic is cluttered with old furniture and an ominous feeling looms. An old rocking chair creaks.");
    hauntedHouse[4].hasGhost = 0; // No ghost
    hauntedHouse[4].nextRoom[0] = 1; // Goes to Living Room
    hauntedHouse[4].nextRoom[1] = 2; // Goes to Kitchen
    hauntedHouse[4].nextRoom[2] = 3; // Goes to Basement
}

void printRoom(Room* room) {
    printf("\n=== %s ===\n", room->name);
    printf("%s\n", room->description);
    if(room->hasGhost) {
        printf("A ghost lurks here...\n");
    }
}

void gameLoop() {
    int currentRoom = 0;
    char choice[2];

    while(1) {
        printRoom(&hauntedHouse[currentRoom]);
        printf("Choose a room to explore:\n");
        
        for(int i = 0; i < MAX_CHOICES; i++) {
            if(hauntedHouse[currentRoom].nextRoom[i] >= 0)
                printf("%d: %s\n", i, hauntedHouse[hauntedHouse[currentRoom].nextRoom[i]].name);
        }

        printf("Enter choice (0-%d): ", MAX_CHOICES - 1);
        fgets(choice, sizeof(choice), stdin);
        
        int selected = atoi(choice);
        if(selected >= 0 && selected < MAX_CHOICES && hauntedHouse[currentRoom].nextRoom[selected] >= 0) {
            currentRoom = hauntedHouse[currentRoom].nextRoom[selected];
        } else {
            printf("Invalid choice! Please choose again.\n");
        }
        
        // Optionally add exit condition or game over based on ghost encounters
        if(hauntedHouse[currentRoom].hasGhost) {
            printf("A ghost has caught you! Game Over!\n");
            break;
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness
    initializeRooms();
    printf("Welcome to the Haunted House Simulator!\n");
    gameLoop();
    return 0;
}