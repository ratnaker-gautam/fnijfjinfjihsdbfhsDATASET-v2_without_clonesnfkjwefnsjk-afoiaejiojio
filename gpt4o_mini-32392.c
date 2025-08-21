//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

void printWelcome();
void printInstructions();
void gameLoop();
void room1();
void room2();
void room3();
void room4();

int main() {
    printWelcome();
    printInstructions();
    gameLoop();
    return 0;
}

void printWelcome() {
    printf("====================================\n");
    printf("       Escape the Haunted Castle    \n");
    printf("====================================\n");
    printf("You find yourself trapped in a spooky castle. Your goal is to escape!\n");
}

void printInstructions() {
    printf("Instructions:\n");
    printf(" - Type commands to explore rooms, find items, and solve puzzles.\n");
    printf(" - Commands: go [room], take [item], use [item], inventory, quit\n");
    printf(" - Rooms: room1, room2, room3, room4\n");
}

void gameLoop() {
    char input[MAX_INPUT];
    int currentRoom = 1;
    char inventory[3][20];
    int inventoryCount = 0;

    while (1) {
        switch (currentRoom) {
            case 1:
                room1();
                break;
            case 2:
                room2();
                break;
            case 3:
                room3();
                break;
            case 4:
                room4();
                break;
            default:
                printf("Invalid room! Exiting game...\n");
                return;
        }
        
        printf("\n>> ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character
        
        if (strncmp(input, "go ", 3) == 0) {
            if (strcmp(input + 3, "room2") == 0 && currentRoom == 1) {
                currentRoom = 2;
            } else if (strcmp(input + 3, "room3") == 0 && currentRoom == 2) {
                currentRoom = 3;
            } else if (strcmp(input + 3, "room4") == 0 && currentRoom == 3) {
                currentRoom = 4;
            } else if (strcmp(input + 3, "room1") == 0 && currentRoom == 4) {
                currentRoom = 1;
            } else {
                printf("You can't go there!\n");
            }
        } else if (strncmp(input, "take ", 5) == 0) {
            if (currentRoom == 1 && strcmp(input + 5, "key") == 0) {
                strcpy(inventory[inventoryCount++], "key");
                printf("You took the key!\n");
            } else if (currentRoom == 2 && strcmp(input + 5, "map") == 0) {
                strcpy(inventory[inventoryCount++], "map");
                printf("You took the map!\n");
            } else {
                printf("There's nothing to take.\n");
            }
        } else if (strncmp(input, "use ", 4) == 0) {
            if (strcmp(input + 4, "key") == 0 && currentRoom == 4) {
                printf("You unlocked the door and escaped the castle!\n");
                return;
            } else {
                printf("You can't use that here!\n");
            }
        } else if (strcmp(input, "inventory") == 0) {
            printf("Your inventory: ");
            for (int i = 0; i < inventoryCount; i++) {
                printf("%s ", inventory[i]);
            }
            printf("\n");
        } else if (strcmp(input, "quit") == 0) {
            printf("Thanks for playing!\n");
            return;
        } else {
            printf("I don't understand that command.\n");
        }
    }
}

void room1() {
    printf("You are in a dark room. There's a door to the east.\n");
    printf("You see a key on the table.\n");
}

void room2() {
    printf("You enter a dusty library filled with old books. \n");
    printf("There's a door to the south back to the first room and a door to the east.\n");
    printf("You see a map on the desk.\n");
}

void room3() {
    printf("This room is filled with eerie paintings. \n");
    printf("There are doors to the west back to room 2 and to the south into room 4.\n");
}

void room4() {
    printf("You have entered the final room. There is a locked door to the north that leads outside.\n");
    printf("You need a key to escape!\n");
}