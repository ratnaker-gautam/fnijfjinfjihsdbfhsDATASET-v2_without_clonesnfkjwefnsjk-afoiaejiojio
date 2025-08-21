//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 5
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int found;
} Item;

typedef struct {
    char description[256];
    Item items[MAX_ITEMS];
    int item_count;
} Location;

typedef struct {
    int health;
    int score;
    Location *current_location;
} Player;

void initialize_items(Location *location) {
    strcpy(location->items[0].name, "Ancient Key");
    location->items[0].found = 0;
    
    strcpy(location->items[1].name, "Mystic Stone");
    location->items[1].found = 0;
    
    strcpy(location->items[2].name, "Golden Amulet");
    location->items[2].found = 0;
    
    strcpy(location->items[3].name, "Map of Secrets");
    location->items[3].found = 0;

    strcpy(location->items[4].name, "Potion of Wisdom");
    location->items[4].found = 0;

    location->item_count = MAX_ITEMS;
}

void enter_location(Location *location) {
    printf("You have entered a mysterious area: %s\n", location->description);
    for (int i = 0; i < location->item_count; i++) {
        if (!location->items[i].found) {
            printf("You see a %s here.\n", location->items[i].name);
        }
    }
}

void find_item(Player *player, Location *location, const char *item_name) {
    for (int i = 0; i < location->item_count; i++) {
        if (strcmp(location->items[i].name, item_name) == 0 && !location->items[i].found) {
            location->items[i].found = 1;
            player->score += 10; // increase score for finding the item
            printf("You have found: %s! Your score is now: %d\n", item_name, player->score);
            return;
        }
    }
    printf("Item '%s' not found here or already collected.\n", item_name);
}

void display_status(Player *player) {
    printf("\nPlayer Status: \nHealth: %d \nScore: %d\n", player->health, player->score);
}

int main() {
    Player player;
    player.health = 100;
    player.score = 0;

    Location location;
    strcpy(location.description, "A dimly lit cave filled with sparkling crystals.");

    initialize_items(&location);
    player.current_location = &location;

    char command[50];
    printf("Welcome to the Adventure Game!\n");
    
    enter_location(player.current_location);

    while (1) {
        display_status(&player);
        printf("Enter command (find <item>, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Trim newline

        if (strncmp(command, "find ", 5) == 0) {
            find_item(&player, player.current_location, command + 5);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the game. Your final score was: %d\n", player.score);
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}