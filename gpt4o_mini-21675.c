//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 5

typedef struct {
    char name[20];
    char description[100];
    int hasGhost; // 1 if there's a ghost, 0 otherwise
} Room;

void initializeRooms(Room rooms[]) {
    // Initialize rooms with names and descriptions
    strcpy(rooms[0].name, "Entrance Hall");
    strcpy(rooms[0].description, "You are in a dimly lit entrance hall. An uneasy feeling fills the air.");
    rooms[0].hasGhost = rand() % 2;

    strcpy(rooms[1].name, "Dining Room");
    strcpy(rooms[1].description, "A long dining table is set for a feast that never happened. Shadows dance nearby.");
    rooms[1].hasGhost = rand() % 2;

    strcpy(rooms[2].name, "Library");
    strcpy(rooms[2].description, "Old books line the shelves, and a shiver runs down your spine. Something isn't right.");
    rooms[2].hasGhost = rand() % 2;

    strcpy(rooms[3].name, "Bedroom");
    strcpy(rooms[3].description, "The bed is unmade, and whispers echo around you. Try to keep calm...");
    rooms[3].hasGhost = rand() % 2;

    strcpy(rooms[4].name, "Basement");
    strcpy(rooms[4].description, "The stairs creak as you descend. The air is damp and cold, and you feel watched.");
    rooms[4].hasGhost = rand() % 2;
}

void visitRoom(Room room) {
    printf("\nYou enter the %s.\n", room.name);
    printf("%s\n", room.description);
    
    if (room.hasGhost) {
        printf("A ghost appears! You feel a chill run down your spine.\n");
        printf("You run back in fear!\n\n");
    } else {
        printf("The room seems safe. You can explore further.\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generator
    Room rooms[MAX_ROOMS];
    
    initializeRooms(rooms);
    
    int choice;
    do {
        printf("Welcome to the Haunted House Simulator!\n");
        printf("Choose a room to explore:\n");
        for (int i = 0; i < MAX_ROOMS; i++) {
            printf("%d. %s\n", i + 1, rooms[i].name);
        }
        
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        if (choice > 0 && choice <= MAX_ROOMS) {
            visitRoom(rooms[choice - 1]);
        } else if (choice == 0) {
            printf("Exiting the Haunted House Simulator. Goodbye!\n");
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);
    
    return 0;
}