//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define MAX_ROOMS 10
#define MAX_DOORS 4
#define CHANCE_OF_DOOR 50 // Percentage chance of a door being present

// Room structure
typedef struct Room {
    int numDoors;
    int doors[MAX_DOORS];
    int visited;
} Room;

// Global variables
Room rooms[MAX_ROOMS];
int currentRoom;

// Function prototypes
void initialiseRooms();
void printRooms();
void exploreRoom();
int getRandomNumber(int min, int max);

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialise the rooms
    initialiseRooms();

    // Print the rooms
    printRooms();

    // Start exploring the house
    while (1) {
        exploreRoom();
    }

    return 0;
}

// Function to initialise the rooms
void initialiseRooms() {
    // Loop through each room
    for (int i = 0; i < MAX_ROOMS; i++) {
        // Set the number of doors to 0
        rooms[i].numDoors = 0;

        // Loop through each door
        for (int j = 0; j < MAX_DOORS; j++) {
            // Set the door to -1 to indicate that it is not present
            rooms[i].doors[j] = -1;
        }

        // Set the visited flag to 0
        rooms[i].visited = 0;
    }

    // Set the current room to 0
    currentRoom = 0;

    // Loop through each room and randomly generate doors
    for (int i = 0; i < MAX_ROOMS; i++) {
        // Loop through each door
        for (int j = 0; j < MAX_DOORS; j++) {
            // Generate a random number to determine if a door is present
            int randomNumber = getRandomNumber(0, 100);

            // If the random number is less than the chance of a door, then add a door to the room
            if (randomNumber < CHANCE_OF_DOOR) {
                rooms[i].doors[rooms[i].numDoors++] = j;
            }
        }
    }
}

// Function to print the rooms
void printRooms() {
    // Loop through each room
    for (int i = 0; i < MAX_ROOMS; i++) {
        // Print the room number
        printf("Room %d:\n", i);

        // Print the number of doors in the room
        printf("Number of doors: %d\n", rooms[i].numDoors);

        // Print the doors in the room
        printf("Doors: ");
        for (int j = 0; j < rooms[i].numDoors; j++) {
            printf("%d ", rooms[i].doors[j]);
        }
        printf("\n");

        // Print a newline character
        printf("\n");
    }
}

// Function to explore a room
void exploreRoom() {
    // Get the current room
    Room room = rooms[currentRoom];

    // Print the current room
    printf("You are in room %d.\n", currentRoom);

    // If the room has not been visited, then print a description of the room
    if (!room.visited) {
        printf("The room is dark and dusty. You can see a door to the north.\n");
    }

    // Set the room to visited
    room.visited = 1;

    // Get the player's input
    char input;
    printf("What do you want to do? (n/s/e/w/q): ");
    scanf(" %c", &input);

    // Handle the player's input
    switch (input) {
        case 'n':
            // Move to the north
            currentRoom = room.doors[0];
            break;
        case 's':
            // Move to the south
            currentRoom = room.doors[1];
            break;
        case 'e':
            // Move to the east
            currentRoom = room.doors[2];
            break;
        case 'w':
            // Move to the west
            currentRoom = room.doors[3];
            break;
        case 'q':
            // Quit the game
            exit(0);
        default:
            // Invalid input
            printf("Invalid input.\n");
            break;
    }
}

// Function to generate a random number between min and max
int getRandomNumber(int min, int max) {
    return rand() % (max - min + 1) + min;
}