//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INVENTORY 5

typedef struct {
    char name[30];
    char description[100];
} Item;

typedef struct {
    char name[30];
    char description[100];
    Item inventory[MAX_INVENTORY];
    int inventory_count;
} Player;

void show_instructions() {
    printf("Welcome to the Peaceful Adventure Game!\n");
    printf("You can perform the following actions:\n");
    printf("1. Look\n");
    printf("2. Pick an item\n");
    printf("3. Show inventory\n");
    printf("4. Exit\n");
}

void look_around(Player *player) {
    printf("You are in a peaceful village surrounded by lush green fields.\n");
    printf("There are beautiful flowers and trees all around.\n");
    printf("You see a shimmering pond to the east and a small cottage to the west.\n");

    printf("Nearby, you notice:\n");
    printf("1. A beautiful flower (type 'pick flower' to pick it)\n");
    printf("2. A shiny stone (type 'pick stone' to pick it)\n");
}

void pick_item(Player *player, const char *item_name, const char *item_description) {
    if (player->inventory_count >= MAX_INVENTORY) {
        printf("Your inventory is full! You can't pick up more items.\n");
        return;
    }

    strcpy(player->inventory[player->inventory_count].name, item_name);
    strcpy(player->inventory[player->inventory_count].description, item_description);
    player->inventory_count++;

    printf("You picked up a %s!\n", item_name);
}

void show_inventory(Player *player) {
    if (player->inventory_count == 0) {
        printf("Your inventory is empty.\n");
        return;
    }

    printf("Your inventory contains:\n");
    for (int i = 0; i < player->inventory_count; i++) {
        printf("%d. %s - %s\n", i + 1, player->inventory[i].name, player->inventory[i].description);
    }
}

int main() {
    Player player;
    player.inventory_count = 0;
    strcpy(player.name, "Adventurer");
    strcpy(player.description, "A curious soul exploring the peaceful village.");

    char input[100];
    show_instructions();

    while (1) {
        printf("\nWhat would you like to do? ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "look") == 0) {
            look_around(&player);
        } else if (strcmp(input, "pick flower") == 0) {
            pick_item(&player, "Flower", "A beautiful flower with vibrant petals.");
        } else if (strcmp(input, "pick stone") == 0) {
            pick_item(&player, "Stone", "A shiny stone that reflects the sunlight.");
        } else if (strcmp(input, "show inventory") == 0) {
            show_inventory(&player);
        } else if (strcmp(input, "exit") == 0) {
            printf("Thank you for playing! Have a peaceful day!\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}