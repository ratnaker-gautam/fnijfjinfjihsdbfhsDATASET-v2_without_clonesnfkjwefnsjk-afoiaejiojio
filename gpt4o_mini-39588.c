//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100
#define MAX_ITEMS 10
#define MAX_LOCATIONS 5

typedef struct {
    char name[MAX_INPUT];
    int is_taken;
} Item;

typedef struct {
    char description[MAX_INPUT];
    Item items[MAX_ITEMS];
    int item_count;
} Location;

typedef struct {
    char name[MAX_INPUT];
    Location *current_location;
} Player;

void setup_game(Player *player, Location locations[]);
void display_location(Player *player);
void take_item(Player *player, char *item_name);
void list_items(Player *player);
void move(Player *player, int direction);
void process_input(Player *player, char *input, Location locations[]);

int main() {
    Player player;
    Location locations[MAX_LOCATIONS];
    
    setup_game(&player, locations);
    
    char input[MAX_INPUT];
    while(1) {
        display_location(&player);
        printf("What do you want to do? ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0;  // Remove newline character
        process_input(&player, input, locations);
    }
    
    return 0;
}

void setup_game(Player *player, Location locations[]) {
    strcpy(player->name, "Adventurer");
    
    // Creating locations
    strcpy(locations[0].description, "You are in a dimly lit cave. There are torches on the walls.");
    locations[0].item_count = 2;
    strcpy(locations[0].items[0].name, "Torch");
    locations[0].items[0].is_taken = 0; // Not taken
    strcpy(locations[0].items[1].name, "Map");
    locations[0].items[1].is_taken = 0; // Not taken

    strcpy(locations[1].description, "You are in a dense forest. The air is fresh and smells of pine.");
    locations[1].item_count = 1;
    strcpy(locations[1].items[0].name, "Herb");
    locations[1].items[0].is_taken = 0;

    strcpy(locations[2].description, "You're at the edge of a cliff, overlooking a vast ocean.");
    locations[2].item_count = 0; // No items

    strcpy(locations[3].description, "A tranquil lake surrounds you. The water is crystal clear.");
    locations[3].item_count = 1;
    strcpy(locations[3].items[0].name, "Fishing Rod");
    locations[3].items[0].is_taken = 0;

    strcpy(locations[4].description, "In a small village, there are many houses. People are milling about.");
    locations[4].item_count = 2;
    strcpy(locations[4].items[0].name, "Food");
    locations[4].items[0].is_taken = 0;
    strcpy(locations[4].items[1].name, "Potion");
    locations[4].items[1].is_taken = 0;

    // Initially set player's location
    player->current_location = &locations[0];
}

void display_location(Player *player) {
    printf("\n--- %s's Location ---\n", player->name);
    printf("%s\n", player->current_location->description);
    list_items(player);
}

void list_items(Player *player) {
    Location *location = player->current_location;
    if (location->item_count == 0) {
        printf("There are no items here.\n");
    } else {
        printf("Items available:\n");
        for (int i = 0; i < location->item_count; i++) {
            if (!location->items[i].is_taken) {
                printf(" - %s\n", location->items[i].name);
            }
        }
    }
}

void take_item(Player *player, char *item_name) {
    Location *loc = player->current_location;
    for (int i = 0; i < loc->item_count; i++) {
        if (strcmp(loc->items[i].name, item_name) == 0 && !loc->items[i].is_taken) {
            loc->items[i].is_taken = 1; // Take the item
            printf("You have taken the %s.\n", item_name);
            return;
        }
    }
    printf("Item not found or already taken.\n");
}

void move(Player *player, int direction) {
    // Movement logic
    if (direction < 0 || direction >= MAX_LOCATIONS) {
        printf("You can't go that way.\n");
        return;
    }
    player->current_location = &player->current_location[direction];
    printf("You moved to a new location.\n");
}

void process_input(Player *player, char *input, Location locations[]) {
    if (strncmp(input, "take ", 5) == 0) {
        take_item(player, input + 5);
    } else if (strcmp(input, "list") == 0) {
        list_items(player);
    } else if (strncmp(input, "move ", 5) == 0) {
        int direction = atoi(input + 5);
        move(player, direction);
    } else {
        printf("Unknown command: %s\n", input);
    }
}