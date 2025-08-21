//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    char description[255];
    int hasGhost;
} Room;

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].name, "The Foyer");
    strcpy(rooms[0].description, "A dimly lit entrance with old portraits staring at you.");
    rooms[0].hasGhost = 0;

    strcpy(rooms[1].name, "The Library");
    strcpy(rooms[1].description, "Dusty shelves filled with ancient books. A strange chill runs through.");
    rooms[1].hasGhost = 1;

    strcpy(rooms[2].name, "The Kitchen");
    strcpy(rooms[2].description, "Old utensils and a lingering smell of something burnt.");
    rooms[2].hasGhost = 0;

    strcpy(rooms[3].name, "The Attic");
    strcpy(rooms[3].description, "Creaky floorboards and cobwebs everywhere. It's mostly dark.");
    rooms[3].hasGhost = 1;

    strcpy(rooms[4].name, "The Basement");
    strcpy(rooms[4].description, "A musty smell of dampness surrounds this chilling room.");
    rooms[4].hasGhost = 1;
}

void enterRoom(Room *room) {
    printf("You entered %s.\n", room->name);
    printf("%s\n", room->description);
    
    if (room->hasGhost) {
        printf("Suddenly, a ghost appears! You're scared.\n");
    } else {
        printf("There's a feeling of calmness in this room.\n");
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    char choice;
    int roomIndex = 0;

    srand(time(NULL));
    initializeRooms(rooms);

    printf("Welcome to the Haunted House Simulator!\n");
    printf("You can explore the haunted house, but be ready for surprises!\n");

    while (1) {
        enterRoom(&rooms[roomIndex]);
        printf("Do you want to explore another room? (y/n): ");
        scanf(" %c", &choice);

        if (choice == 'n' || choice == 'N') {
            printf("Thank you for exploring the haunted house. Goodbye!\n");
            break;
        }

        roomIndex = rand() % MAX_ROOMS;  // Move to a random room
        printf("\n");
    }

    return 0;
}