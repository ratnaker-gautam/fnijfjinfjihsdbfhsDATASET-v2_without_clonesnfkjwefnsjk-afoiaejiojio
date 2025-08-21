//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100
#define ROOM_COUNT 5

typedef struct {
    char description[MAX_INPUT];
    char choices[MAX_INPUT];
    int nextRoom[3]; // up to 3 choices
} Room;

Room rooms[ROOM_COUNT];

void setupRooms() {
    // Room 0
    strcpy(rooms[0].description, "You are in a dark forest. You hear rustling around you.");
    strcpy(rooms[0].choices, "1. Follow the path\n2. Climb a tree\n3. Sit down and rest");
    rooms[0].nextRoom[0] = 1; // Path
    rooms[0].nextRoom[1] = 2; // Tree
    rooms[0].nextRoom[2] = 4; // Rest

    // Room 1
    strcpy(rooms[1].description, "You find yourself on a narrow path. The trees are thick.");
    strcpy(rooms[1].choices, "1. Continue forward\n2. Turn back\n3. Explore the bushes");
    rooms[1].nextRoom[0] = 3; // Continue
    rooms[1].nextRoom[1] = 0; // Back
    rooms[1].nextRoom[2] = 2; // Explore

    // Room 2
    strcpy(rooms[2].description, "You've climbed a tree and can see the forest from here.");
    strcpy(rooms[2].choices, "1. Climb higher\n2. Go down\n3. Jump to the next tree");
    rooms[2].nextRoom[0] = 4; // Higher
    rooms[2].nextRoom[1] = 0; // Down
    rooms[2].nextRoom[2] = 3; // Jump

    // Room 3
    strcpy(rooms[3].description, "You reach a clearing with an abandoned cabin.");
    strcpy(rooms[3].choices, "1. Enter the cabin\n2. Look around\n3. Go back to the path");
    rooms[3].nextRoom[0] = 4; // Enter
    rooms[3].nextRoom[1] = 1; // Look
    rooms[3].nextRoom[2] = 1; // Back

    // Room 4
    strcpy(rooms[4].description, "You have found a treasure chest filled with gold!");
    strcpy(rooms[4].choices, "1. Take the gold\n2. Leave it\n3. Open a different chest");
    rooms[4].nextRoom[0] = 4; // Take
    rooms[4].nextRoom[1] = 0; // Leave
    rooms[4].nextRoom[2] = 0; // Different (assumed to be a dead end)
}

void printCurrentRoom(int roomIndex) {
    printf("\n%s\n", rooms[roomIndex].description);
    printf("Choices:\n%s\n", rooms[roomIndex].choices);
}

int main() {
    char input[MAX_INPUT];
    int currentRoom = 0;
    int choice = 0;

    setupRooms();

    while (1) {
        printCurrentRoom(currentRoom);
        printf("What do you want to do? (enter choice number): ");
        fgets(input, MAX_INPUT, stdin);
        choice = atoi(input) - 1; // convert input to integer and adjust for array indexing
        
        if (choice < 0 || choice > 2) {
            printf("Invalid choice! Try again.\n");
            continue;
        }

        currentRoom = rooms[currentRoom].nextRoom[choice];

        if (currentRoom == 4 && choice == 0) {
            printf("Congratulations! You took the gold and completed your adventure!\n");
            break;
        } else if (currentRoom == 0 && choice == 1) {
            printf("You sit down and rest. The forest is calm. You can go back to your adventure!\n");
        } else if (currentRoom == 0 && choice == 2) {
            printf("You climbed a tree and fell asleep. Luckily you woke up safe.\n");
        } else if (currentRoom == 4 && choice == 1) {
            printf("You left the gold untouched and stepped out into the forest.\n");
        }
    }

    return 0;
}