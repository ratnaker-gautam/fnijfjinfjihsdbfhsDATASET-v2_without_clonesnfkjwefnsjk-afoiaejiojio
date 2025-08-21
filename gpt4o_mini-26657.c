//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_ACTIONS 5
#define MAX_DESC_LENGTH 256

typedef struct {
    char name[30];
    char description[MAX_DESC_LENGTH];
} Item;

typedef struct {
    char name[30];
    char description[MAX_DESC_LENGTH];
    Item items[MAX_ITEMS];
    int item_count;
} Location;

typedef struct {
    Location locations[MAX_ITEMS];
    int location_count;
    int current_location;
} Game;

void initialize_game(Game *game) {
    game->location_count = 3;
    game->current_location = 0;

    // Location 1: Spaceship Cockpit
    strcpy(game->locations[0].name, "Spaceship Cockpit");
    strcpy(game->locations[0].description, "You are in a high-tech cockpit filled with blinking lights and screens.");
    game->locations[0].item_count = 1;
    strcpy(game->locations[0].items[0].name, "Navigator");
    strcpy(game->locations[0].items[0].description, "A complex device that charts your course through the stars.");

    // Location 2: Alien Planet
    strcpy(game->locations[1].name, "Alien Planet");
    strcpy(game->locations[1].description, "The surface is covered with strange flora and alien structures.");
    game->locations[1].item_count = 2;
    strcpy(game->locations[1].items[0].name, "Strange Artifact");
    strcpy(game->locations[1].items[0].description, "An unknown object emitting a faint glow.");
    strcpy(game->locations[1].items[1].name, "Alien Flora");
    strcpy(game->locations[1].items[1].description, "A plant that seems to pulse with life.");

    // Location 3: Space Station
    strcpy(game->locations[2].name, "Space Station Dock");
    strcpy(game->locations[2].description, "A bustling dock with spaceships coming and going.");
    game->locations[2].item_count = 0;
}

void describe_current_location(Game *game) {
    Location *loc = &game->locations[game->current_location];
    
    printf("You are in: %s\n", loc->name);
    printf("%s\n", loc->description);
    
    if (loc->item_count > 0) {
        printf("Items here:\n");
        for (int i = 0; i < loc->item_count; i++) {
            printf("- %s: %s\n", loc->items[i].name, loc->items[i].description);
        }
    } else {
        printf("There are no items here.\n");
    }
}

void change_location(Game *game, int new_location) {
    if (new_location >= 0 && new_location < game->location_count) {
        game->current_location = new_location;
        printf("You travel to the %s.\n", game->locations[new_location].name);
    } else {
        printf("You cannot go there!\n");
    }
}

void list_actions() {
    printf("What would you like to do?\n");
    printf("1. Look around\n");
    printf("2. Move to another location\n");
    printf("3. Pick up an item\n");
    printf("4. Examine an item\n");
    printf("5. Exit game\n");
}

void pick_up_item(Game *game) {
    Location *loc = &game->locations[game->current_location];
    
    if (loc->item_count > 0) {
        printf("Which item would you like to pick up?\n");
        for (int i = 0; i < loc->item_count; i++) {
            printf("%d. %s\n", i + 1, loc->items[i].name);
        }
        
        int choice;
        scanf("%d", &choice);
        
        if (choice > 0 && choice <= loc->item_count) {
            printf("You picked up the %s.\n", loc->items[choice - 1].name);
            for (int i = choice - 1; i < loc->item_count - 1; i++) {
                loc->items[i] = loc->items[i + 1];
            }
            loc->item_count--;
        } else {
            printf("Invalid choice!\n");
        }
    } else {
        printf("There are no items to pick up!\n");
    }
}

void examine_item(Game *game) {
    Location *loc = &game->locations[game->current_location];
    
    if (loc->item_count > 0) {
        printf("Which item would you like to examine?\n");
        for (int i = 0; i < loc->item_count; i++) {
            printf("%d. %s\n", i + 1, loc->items[i].name);
        }
        
        int choice;
        scanf("%d", &choice);
        
        if (choice > 0 && choice <= loc->item_count) {
            printf("Examine %s: %s\n", loc->items[choice - 1].name, loc->items[choice - 1].description);
        } else {
            printf("Invalid choice!\n");
        }
    } else {
        printf("No items to examine!\n");
    }
}

int main() {
    Game game;
    initialize_game(&game);
    
    while (1) {
        printf("\n");
        describe_current_location(&game);
        list_actions();
        
        int action;
        printf("Enter the action number: ");
        scanf("%d", &action);
        
        switch (action) {
            case 1:
                describe_current_location(&game);
                break;
            case 2:
                printf("Choose your location:\n");
                printf("0. Cockpit\n");
                printf("1. Alien Planet\n");
                printf("2. Space Station Dock\n");
                
                int loc_choice;
                printf("Enter location number: ");
                scanf("%d", &loc_choice);
                change_location(&game, loc_choice);
                break;
            case 3:
                pick_up_item(&game);
                break;
            case 4:
                examine_item(&game);
                break;
            case 5:
                printf("Thank you for playing the Space Adventure!\n");
                exit(0);
                break;
            default:
                printf("Invalid action!\n");
                break;
        }
    }
    
    return 0;
}