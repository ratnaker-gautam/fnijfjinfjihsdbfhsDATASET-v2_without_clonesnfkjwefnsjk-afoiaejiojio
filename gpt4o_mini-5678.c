//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

typedef struct {
    char description[MAX_INPUT];
    int north;
    int south;
    int east;
    int west;
} Room;

Room forest[5];
int currentRoom = 0;

void initRooms() {
    // Room 0
    strcpy(forest[0].description, "You are at the entrance of the Dark Forest. Paths lead north and east.");
    forest[0].north = 1;
    forest[0].south = -1;  // No room to the south
    forest[0].east = 2;
    forest[0].west = -1;   // No room to the west

    // Room 1
    strcpy(forest[1].description, "You find yourself in a glade filled with ancient trees. A path leads back south.");
    forest[1].north = -1;  // No room to the north
    forest[1].south = 0;
    forest[1].east = -1;   // No room to the east
    forest[1].west = -1;   // No room to the west

    // Room 2
    strcpy(forest[2].description, "You are at a bubbling brook with clear water. There are paths leading west and north.");
    forest[2].north = 3;
    forest[2].south = -1;  // No room to the south
    forest[2].east = -1;   // No room to the east
    forest[2].west = 0;

    // Room 3
    strcpy(forest[3].description, "You have reached a dark cave. It is very quiet here. Only a path to the south.");
    forest[3].north = -1;  // No room to the north
    forest[3].south = 2;
    forest[3].east = -1;   // No room to the east
    forest[3].west = -1;   // No room to the west

    // Room 4
    strcpy(forest[4].description, "You stumble upon a beautiful clearing with enchanting flowers. Paths lead east and south.");
    forest[4].north = -1;  // No room to the north
    forest[4].south = -1;  // No room to the south
    forest[4].east = -1;   // No room to the east
    forest[4].west = -1;   // No room to the west
}

void displayRoom() {
    printf("%s\n", forest[currentRoom].description);
}

void move(char direction) {
    switch (direction) {
        case 'n':
            if (forest[currentRoom].north != -1) {
                currentRoom = forest[currentRoom].north;
            } else {
                printf("You can't go that way!\n");
            }
            break;
        case 's':
            if (forest[currentRoom].south != -1) {
                currentRoom = forest[currentRoom].south;
            } else {
                printf("You can't go that way!\n");
            }
            break;
        case 'e':
            if (forest[currentRoom].east != -1) {
                currentRoom = forest[currentRoom].east;
            } else {
                printf("You can't go that way!\n");
            }
            break;
        case 'w':
            if (forest[currentRoom].west != -1) {
                currentRoom = forest[currentRoom].west;
            } else {
                printf("You can't go that way!\n");
            }
            break;
        default:
            printf("Invalid direction! Use 'n', 's', 'e', or 'w'.\n");
            break;
    }
}

int main() {
    char input[MAX_INPUT];

    printf("Welcome to the Dark Forest Adventure!\n");
    printf("Navigate through the forest and uncover its secrets.\n");
    
    initRooms();
    displayRoom();

    while (1) {
        printf("Choose a direction (n/s/e/w) or type 'exit' to quit: ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            printf("Thanks for playing! Goodbye!\n");
            break;
        }

        move(input[0]);
        displayRoom();
    }

    return 0;
}