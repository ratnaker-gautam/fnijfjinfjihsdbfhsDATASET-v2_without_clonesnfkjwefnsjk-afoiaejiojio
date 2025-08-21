//GPT-4o-mini DATASET v1.0 Category: Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INVENTORY 5
#define MAX_DESCRIPTION_LEN 100
#define NUM_LOCATIONS 5

typedef struct {
    char name[20];
    char description[MAX_DESCRIPTION_LEN];
} Location;

typedef struct {
    char name[20];
} Item;

typedef struct {
    Item inventory[MAX_INVENTORY];
    int itemCount;
} Player;

Location locations[NUM_LOCATIONS] = {
    {"Beach", "A sandy beach with gentle waves."},
    {"Cave", "A dark cave with hidden treasures."},
    {"Forest", "A dense forest filled with mysterious sounds."},
    {"Ruins", "Ancient ruins that hold secrets."},
    {"Mountain", "A high mountain with a breathtaking view."}
};

void displayLocation(int loc) {
    printf("You are at the %s.\n", locations[loc].name);
    printf("%s\n", locations[loc].description);
}

void initPlayer(Player *player) {
    player->itemCount = 0;
}

void pickItem(Player *player, const char *itemName) {
    if (player->itemCount < MAX_INVENTORY) {
        strcpy(player->inventory[player->itemCount].name, itemName);
        player->itemCount++;
        printf("You picked up a %s.\n", itemName);
    } else {
        printf("Your inventory is full! Can't pick up %s.\n", itemName);
    }
}

void showInventory(const Player *player) {
    printf("Your inventory:\n");
    for (int i = 0; i < player->itemCount; i++) {
        printf("%d. %s\n", i + 1, player->inventory[i].name);
    }
}

int main() {
    Player player;
    int currentLocation = 0;
    char command[50];
    srand(time(0));

    initPlayer(&player);

    printf("Welcome to Mystery Island!\n");
    while (1) {
        displayLocation(currentLocation);

        printf("Enter a command (look, move <location>, pick <item>, inventory, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0'; // Remove newline character

        if (strncmp(command, "look", 4) == 0) {
            printf("You look around and see:\n");
            if (currentLocation == 0) {
                printf("- A shiny shell\n");
                pickItem(&player, "Shiny Shell");
            }
            else if (currentLocation == 1) {
                printf("- A glowing gem\n");
                pickItem(&player, "Glowing Gem");
            }
            else if (currentLocation == 2) {
                printf("- An ancient artifact\n");
                pickItem(&player, "Ancient Artifact");
            }
            else if (currentLocation == 3) {
                printf("- A mysterious scroll\n");
                pickItem(&player, "Mysterious Scroll");
            }
            else if (currentLocation == 4) {
                printf("- A beautiful flower\n");
                pickItem(&player, "Beautiful Flower");
            }
        } 
        else if (strncmp(command, "move", 4) == 0) {
            char *location = command + 5; // Get the location name
            if (strcmp(location, "Beach") == 0) {
                currentLocation = 0;
            } else if (strcmp(location, "Cave") == 0) {
                currentLocation = 1;
            } else if (strcmp(location, "Forest") == 0) {
                currentLocation = 2;
            } else if (strcmp(location, "Ruins") == 0) {
                currentLocation = 3;
            } else if (strcmp(location, "Mountain") == 0) {
                currentLocation = 4;
            } else {
                printf("Invalid location!\n");
            }
        } 
        else if (strcmp(command, "inventory") == 0) {
            showInventory(&player);
        } 
        else if (strcmp(command, "exit") == 0) {
            printf("Thanks for playing!\n");
            break;
        } 
        else {
            printf("Unknown command. Try again.\n");
        }
    }

    return 0;
}