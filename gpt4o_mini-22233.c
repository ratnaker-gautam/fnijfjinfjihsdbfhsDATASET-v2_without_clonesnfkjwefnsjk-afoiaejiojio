//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 5
#define MAX_ACTIONS 3
#define MAX_LOCATIONS 5
#define NAME_SIZE 20

typedef struct {
    char name[NAME_SIZE];
    int state; // 0 = not collected, 1 = collected
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int item_count;
} Location;

void initialize_locations(Location *locations) {
    strcpy(locations[0].description, "You are in a dimly lit room. There's a door to the north.");
    strcpy(locations[0].items[0].name, "Key");
    strcpy(locations[0].items[0].name, "Old Book");
    locations[0].item_count = 2;

    strcpy(locations[1].description, "You stepped outside into a pitch-black alley. Something feels wrong.");
    strcpy(locations[1].items[0].name, "Faint Whisper");
    strcpy(locations[1].items[1].name, "Shattered Glass");
    locations[1].item_count = 2;

    strcpy(locations[2].description, "A forest with looming trees. The ground rustles with unseen creatures.");
    strcpy(locations[2].items[0].name, "Rusty Medal");
    locations[2].item_count = 1;

    strcpy(locations[3].description, "The abandoned warehouse. An eerie silence fills the air.");
    strcpy(locations[3].items[0].name, "Broken Mirror");
    locations[3].item_count = 1;

    strcpy(locations[4].description, "Your secret hideout. You feel safe here, yet the paranoia creeps in.");
    locations[4].item_count = 0; // Safe room, no items
}

void display_location(Location *location) {
    printf("\n%s\n", location->description);
    for (int i = 0; i < location->item_count; i++) {
        if (location->items[i].state == 0) {
            printf("You see a %s here.\n", location->items[i].name);
        }
    }
}

void collect_item(Location *location, char *item_name) {
    for (int i = 0; i < location->item_count; i++) {
        if (strcmp(location->items[i].name, item_name) == 0 && location->items[i].state == 0) {
            location->items[i].state = 1;
            printf("You collected the %s.\n", item_name);
            return;
        }
    }
    printf("There's no %s here.\n", item_name);
}

int main() {
    Location locations[MAX_LOCATIONS];
    int current_location = 0;
    char action[NAME_SIZE];
    char item[NAME_SIZE];

    // Game initialization
    initialize_locations(locations);

    printf("You awaken in a state of paranoia. Something doesn't feel right...\n");
    while (1) {
        display_location(&locations[current_location]);
        
        printf("\nWhat will you do? (take <item>, look, quit)\n");
        fgets(action, NAME_SIZE, stdin);
        action[strcspn(action, "\n")] = 0; // Remove newline

        if (strncmp(action, "take ", 5) == 0) {
            strncpy(item, action + 5, NAME_SIZE);
            collect_item(&locations[current_location], item);
        } else if (strcmp(action, "look") == 0) {
            printf("You look around cautiously...\n");
        } else if (strcmp(action, "quit") == 0) {
            printf("You decide to end this paranoia. Goodbye!\n");
            break;
        } else {
            printf("Invalid action. You're not sure who to trust...\n");
        }

        // Random paranoia checks
        srand(time(NULL));
        if (rand() % 10 < 3) { // 30% chance to trigger paranoia
            printf("\nA chilling thought strikes you: Are you really alone?\n");
        }
    }

    return 0;
}