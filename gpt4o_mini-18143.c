//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_LOCATIONS 5
#define MAX_COMMAND_LENGTH 100

typedef struct {
    char name[50];
    int collected;
} Item;

typedef struct {
    char description[200];
    Item items[MAX_ITEMS];
    int item_count;
} Location;

typedef struct {
    char name[50];
    Item inventory[MAX_ITEMS];
    int inventory_count;
} Player;

void initializeLocations(Location locations[]) {
    strcpy(locations[0].description, "You are at the entrance of a dark forest. To the north lies deeper woods. To the south, you see a path leading back to the village.");
    locations[0].item_count = 0;

    strcpy(locations[1].description, "You are in a serene glade, filled with beautiful flowers and a small stream. You can go south back to the entrance.");
    strcpy(locations[1].items[0].name, "Flower");
    locations[1].items[0].collected = 0;
    locations[1].item_count = 1;

    strcpy(locations[2].description, "You find yourself in a creepy cave. The walls are damp, and you hear dripping water. You can go north back to the glade or deeper into the cave.");
    strcpy(locations[2].items[0].name, "Mysterious Gem");
    locations[2].items[0].collected = 0;
    locations[2].item_count = 1;

    strcpy(locations[3].description, "You are in a clearing, surrounded by tall trees. A wise old man sits here, offering advice. You can go west back to the cave or east to explore more.");
    locations[3].item_count = 0;

    strcpy(locations[4].description, "You reached the end of the forest. The sun shines brightly here. To the west, you can go back to the clearing.");
    locations[4].item_count = 0;
}

void initializePlayer(Player *player) {
    strcpy(player->name, "Adventurer");
    player->inventory_count = 0;
}

void displayLocation(Location location) {
    printf("%s\n", location.description);
    if (location.item_count > 0) {
        printf("Items available here:\n");
        for (int i = 0; i < location.item_count; i++) {
            if (!location.items[i].collected)
                printf("- %s\n", location.items[i].name);
        }
    }
}

void collectItem(Player *player, Location *location) {
    for (int i = 0; i < location->item_count; i++) {
        if (!location->items[i].collected) {
            location->items[i].collected = 1;
            player->inventory[player->inventory_count++] = location->items[i];
            printf("You have collected: %s\n", location->items[i].name);
            return;
        }
    }
    printf("No items to collect here.\n");
}

void showInventory(Player player) {
    if (player.inventory_count == 0) {
        printf("Your inventory is empty.\n");
    } else {
        printf("Your inventory contains:\n");
        for (int i = 0; i < player.inventory_count; i++) {
            printf("- %s\n", player.inventory[i].name);
        }
    }
}

int main() {
    Location locations[MAX_LOCATIONS];
    Player player;
    int current_location = 0;
    char command[MAX_COMMAND_LENGTH];

    initializeLocations(locations);
    initializePlayer(&player);

    printf("Welcome to the Forest Adventure Game, %s!\n", player.name);
    printf("Type 'help' for a list of commands.\n");

    while (1) {
        displayLocation(locations[current_location]);

        printf("> ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strcmp(command, "north") == 0) {
            if (current_location == 0) current_location = 1;
            else if (current_location == 1) current_location = 2;
            else printf("You can't go that way.\n");
        } else if (strcmp(command, "south") == 0) {
            if (current_location == 1) current_location = 0;
            else printf("You can't go that way.\n");
        } else if (strcmp(command, "east") == 0) {
            if (current_location == 3) current_location = 4;
            else printf("You can't go that way.\n");
        } else if (strcmp(command, "west") == 0) {
            if (current_location == 2) current_location = 1;
            else if (current_location == 4) current_location = 3;
            else printf("You can't go that way.\n");
        } else if (strcmp(command, "collect") == 0) {
            collectItem(&player, &locations[current_location]);
        } else if (strcmp(command, "inventory") == 0) {
            showInventory(player);
        } else if (strcmp(command, "help") == 0) {
            printf("Available commands: north, south, east, west, collect, inventory, help, exit\n");
        } else if (strcmp(command, "exit") == 0) {
            printf("Thank you for playing! Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Type 'help' for assistance.\n");
        }
    }

    return 0;
}