//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 5
#define BUFFER_SIZE 100

typedef struct {
    char description[BUFFER_SIZE];
    char choice1[BUFFER_SIZE];
    char choice2[BUFFER_SIZE];
    int nextRoom1;
    int nextRoom2;
} Room;

void initializeRooms(Room rooms[]) {
    // Room 0: Entrance
    strcpy(rooms[0].description, "You are at the entrance of a dark cave. "
                                  "There are paths to the left and right.");
    strcpy(rooms[0].choice1, "Go left");
    strcpy(rooms[0].choice2, "Go right");
    rooms[0].nextRoom1 = 1; // Left to Room 1
    rooms[0].nextRoom2 = 2; // Right to Room 2

    // Room 1: Left Path
    strcpy(rooms[1].description, "You are on a narrow path lined with trees. "
                                  "The path continues to the left and winds back to the right.");
    strcpy(rooms[1].choice1, "Go left deeper into the path");
    strcpy(rooms[1].choice2, "Return to the entrance");
    rooms[1].nextRoom1 = 3; // Left to Room 3
    rooms[1].nextRoom2 = 0; // Back to Room 0

    // Room 2: Right Path
    strcpy(rooms[2].description, "You find yourself in a clearing filled with flowers. "
                                  "There's a path leading north and another that loops back to the south.");
    strcpy(rooms[2].choice1, "Go north");
    strcpy(rooms[2].choice2, "Return to the entrance");
    rooms[2].nextRoom1 = 4; // North to Room 4
    rooms[2].nextRoom2 = 0; // Back to Room 0

    // Room 3: Deep Path
    strcpy(rooms[3].description, "You've reached a serene pond. "
                                  "You can hear the water flowing.");
    strcpy(rooms[3].choice1, "Sit by the pond");
    strcpy(rooms[3].choice2, "Go back to the narrow path");
    rooms[3].nextRoom1 = 3; // Stay in Room 3
    rooms[3].nextRoom2 = 1; // Back to Room 1

    // Room 4: Forest North
    strcpy(rooms[4].description, "You entered a dense forest. "
                                  "It feels magical here.");
    strcpy(rooms[4].choice1, "Explore the forest");
    strcpy(rooms[4].choice2, "Go back to the clearing");
    rooms[4].nextRoom1 = 4; // Stay in Room 4
    rooms[4].nextRoom2 = 2; // Back to Room 2
}

void playGame() {
    Room rooms[MAX_ROOMS];
    initializeRooms(rooms);
    int currentRoom = 0;
    char choice[BUFFER_SIZE];

    printf("Welcome to the Cave Adventure Game!\n");

    while (1) {
        // Display current room description
        printf("\n%s\n", rooms[currentRoom].description);
        printf("1. %s\n", rooms[currentRoom].choice1);
        printf("2. %s\n", rooms[currentRoom].choice2);
        printf("Choose an option (1 or 2, or type 'exit' to quit): ");
        fgets(choice, BUFFER_SIZE, stdin);
        
        // Remove trailing newline
        choice[strcspn(choice, "\n")] = 0;

        if (strcmp(choice, "exit") == 0) {
            printf("Thanks for playing! Goodbye!\n");
            break;
        }

        // Determine next room based on choice
        if (strcmp(choice, "1") == 0) {
            currentRoom = rooms[currentRoom].nextRoom1;
        } else if (strcmp(choice, "2") == 0) {
            currentRoom = rooms[currentRoom].nextRoom2;
        } else {
            printf("Invalid choice. Try again.\n");
        }

        // Check for potential game-ending conditions
        if (currentRoom == -1) {
            printf("You stumbled into a trap! Game Over!\n");
            break;
        }
    }
}

int main() {
    playGame();
    return 0;
}