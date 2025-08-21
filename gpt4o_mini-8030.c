//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 5
#define MAX_DESCRIPTIONS 3

// Structure to represent a room in the haunted house
typedef struct {
    char description[MAX_DESCRIPTIONS][100];
    int hasGhost;
} Room;

void initializeRooms(Room rooms[]);
void displayRoom(Room room);
int getRandomRoom();
void hauntedHouseSimulator();

int main() {
    printf("Welcome to the Haunted House Simulator!\n\n");
    hauntedHouseSimulator();
    return 0;
}

void initializeRooms(Room rooms[]) {
    // Initialize room descriptions and whether they contain a ghost
    strcpy(rooms[0].description[0], "You step into a dusty room, filled with cobwebs.");
    strcpy(rooms[0].description[1], "There's a cold breeze that makes you shiver.");
    strcpy(rooms[0].description[2], "You hear faint whispers echoing around you.");
    rooms[0].hasGhost = 1; // Room 1 has a ghost

    strcpy(rooms[1].description[0], "This room is brightly lit, almost too bright.");
    strcpy(rooms[1].description[1], "An eerie painting hangs on the wall.");
    strcpy(rooms[1].description[2], "You feel like someone is watching you.");
    rooms[1].hasGhost = 0; // Room 2 is safe

    strcpy(rooms[2].description[0], "The air is thick with the smell of decay.");
    strcpy(rooms[2].description[1], "You hear rattling chains in the corner.");
    strcpy(rooms[2].description[2], "A shadow flits across the wall in front of you.");
    rooms[2].hasGhost = 1; // Room 3 has a ghost

    strcpy(rooms[3].description[0], "An old piano sits in the corner, dust-covered.");
    strcpy(rooms[3].description[1], "You feel a sudden drop in temperature.");
    strcpy(rooms[3].description[2], "A ghostly figure plays a haunting melody.");
    rooms[3].hasGhost = 1; // Room 4 has a ghost 

    strcpy(rooms[4].description[0], "You find yourself in a long, winding corridor.");
    strcpy(rooms[4].description[1], "The walls are lined with portraits of deceased.");
    strcpy(rooms[4].description[2], "You hear footsteps following you closely.");
    rooms[4].hasGhost = 0; // Room 5 is safe
}

void displayRoom(Room room) {
    int randomDescription = rand() % MAX_DESCRIPTIONS;
    printf("%s\n", room.description[randomDescription]);
}

int getRandomRoom() {
    return rand() % NUM_ROOMS;
}

void hauntedHouseSimulator() {
    Room rooms[NUM_ROOMS];
    initializeRooms(rooms);

    char enter;
    int roomNumber;

    printf("Press 'e' to enter the haunted house: ");
    scanf(" %c", &enter);

    if (enter == 'e' || enter == 'E') {
        printf("\nExploring the haunted house...\n");
        srand(time(NULL)); // Seed the random number generator

        while (1) {
            roomNumber = getRandomRoom();
            displayRoom(rooms[roomNumber]);

            if (rooms[roomNumber].hasGhost) {
                printf("Oh no! A ghost appears! You must flee!\n");
                break; // Escape from the haunted house
            } else {
                printf("You are safe for now. Would you like to explore another room? (y/n): ");
                scanf(" %c", &enter);
                if (enter == 'n' || enter == 'N') {
                    printf("Thanks for visiting the haunted house! Until next time.\n");
                    break;
                }
            }
        }
    } else {
        printf("You hesitated. Perhaps next time!\n");
    }
}