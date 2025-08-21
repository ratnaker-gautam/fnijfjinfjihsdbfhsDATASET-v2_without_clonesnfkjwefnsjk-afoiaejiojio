//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 3

typedef struct {
    char name[20];
    int health;
    int has_key;
    int has_sword;
} Player;

typedef struct {
    char description[100];
    int accessible;
} Room;

void displayInstructions() {
    printf("Welcome to the Mysterious Forest Adventure!\n");
    printf("Commands:\n");
    printf("  go [direction] - Move to a new room (north/south/east/west)\n");
    printf("  get [item] - Pick up an item\n");
    printf("  inventory - Show your current items\n");
    printf("  help - Show this help message\n");
    printf("  quit - Exit the game\n");
}

void displayInventory(Player *player) {
    printf("You have:\n");
    if (player->has_key) printf("  - A key\n");
    if (player->has_sword) printf("  - A sword\n");
    if (!player->has_key && !player->has_sword) printf("  - No items.\n");
}

void goToRoom(Room *rooms, int *currentRoomIndex, char *direction) {
    if (strcmp(direction, "north") == 0) {
        if (currentRoomIndex == 0) {
            *currentRoomIndex = 1;
            printf("You move north into a clearing.\n");
        } else {
            printf("You can't go north from here.\n");
        }
    } else if (strcmp(direction, "south") == 0) {
        if (*currentRoomIndex == 1) {
            *currentRoomIndex = 0;
            printf("You move south back to the forest.\n");
        } else {
            printf("You can't go south from here.\n");
        }
    } else {
        printf("Unknown direction. Try north or south.\n");
    }
}

void getItem(Player *player, char *item) {
    if (strcmp(item, "key") == 0) {
        player->has_key = 1;
        printf("You pick up a shiny key.\n");
    } else if (strcmp(item, "sword") == 0) {
        player->has_sword = 1;
        printf("You pick up a rusty sword.\n");
    } else {
        printf("That item doesn't exist here.\n");
    }
}

void enterGame() {
    Player player = {"Hero", 100, 0, 0};
    Room rooms[2] = {
        {"You are in a dense forest. You can go north.", 1},
        {"You are in a beautiful clearing with a key and a sword lying on the ground. You can go south.", 1}
    };
    
    int currentRoomIndex = 0;
    char command[50];
    
    displayInstructions();
    
    while (1) {
        printf("\n%s\n", rooms[currentRoomIndex].description);
        if (rooms[currentRoomIndex].accessible) {
            printf("What do you want to do? ");
            fgets(command, sizeof(command), stdin);
            command[strcspn(command, "\n")] = 0; // Strip newline character
            
            if (strncmp(command, "go ", 3) == 0) {
                goToRoom(rooms, &currentRoomIndex, command + 3);
            } else if (strncmp(command, "get ", 4) == 0) {
                getItem(&player, command + 4);
            } else if (strcmp(command, "inventory") == 0) {
                displayInventory(&player);
            } else if (strcmp(command, "help") == 0) {
                displayInstructions();
            } else if (strcmp(command, "quit") == 0) {
                printf("Thanks for playing! Goodbye!\n");
                break;
            } else {
                printf("Invalid command. Type 'help' for instructions.\n");
            }
        } else {
            printf("This room is not accessible right now.\n");
        }
    }
}

int main() {
    enterGame();
    return 0;
}