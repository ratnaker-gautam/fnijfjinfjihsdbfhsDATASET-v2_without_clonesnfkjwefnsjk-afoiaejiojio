//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_ROOMS 5

typedef struct {
    char name[20];
    int collected;
} Item;

typedef struct {
    char description[100];
    char item_name[20];
} Room;

void initialize_rooms(Room rooms[]) {
    strcpy(rooms[0].description, "You are in the cockpit. The stars are beautiful.");
    strcpy(rooms[0].item_name, "StarMap");
    
    strcpy(rooms[1].description, "You are in the engine room. It's hot and noisy.");
    strcpy(rooms[1].item_name, "EnginePart");
    
    strcpy(rooms[2].description, "You are in the cargo bay. There's some debris here.");
    strcpy(rooms[2].item_name, "SpaceFood");
    
    strcpy(rooms[3].description, "You are in the observation deck. You can see the planets.");
    strcpy(rooms[3].item_name, "Telescope");
    
    strcpy(rooms[4].description, "You are in the escape pod. Prepare for emergency.");
    strcpy(rooms[4].item_name, "EmergencyKit");
}

void print_item(Item items[]) {
    printf("\nCollected Items:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].collected) {
            printf("- %s\n", items[i].name);
        }
    }
    printf("\n");
}

void random_event() {
    int event = rand() % 3; // Random event: 0, 1, 2
    switch (event) {
        case 0:
            printf("You encountered a mysterious alien! Negotiating...\n");
            break;
        case 1:
            printf("Warning! A meteor shower is incoming. You need to act fast!\n");
            break;
        case 2:
            printf("You find an old space log. It contains rare information!\n");
            break;
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    Item items[MAX_ITEMS] = {
        {"StarMap", 0},
        {"EnginePart", 0},
        {"SpaceFood", 0},
        {"Telescope", 0},
        {"EmergencyKit", 0},
        {"", 0}, {"", 0}, {"", 0}, {"", 0}, {"", 0}
    };
    
    int current_room = 0;
    int game_over = 0;

    srand(time(NULL)); // Seed random number generator

    initialize_rooms(rooms);

    printf("Welcome to the Space Adventure!\n\n");

    while (!game_over) {
        printf("Current Room: %s\n", rooms[current_room].description);
        
        // Chance to encounter a random event
        if (rand() % 5 == 0) {
            random_event();
        }

        printf("You see an item: %s\n", rooms[current_room].item_name);
        printf("What do you want to do? (1: Collect Item, 2: Move to Next Room, 3: Exit Game): ");
        
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                for (int i = 0; i < MAX_ITEMS; i++) {
                    if (strcmp(items[i].name, rooms[current_room].item_name) == 0 && !items[i].collected) {
                        items[i].collected = 1;
                        printf("You have collected: %s\n", items[i].name);
                    }
                }
                break;
            case 2:
                current_room++;
                if (current_room >= MAX_ROOMS) {
                    current_room = 0; // Loop back to the first room
                }
                break;
            case 3:
                game_over = 1;
                printf("Thanks for playing! Here's what you've collected:\n");
                print_item(items);
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}