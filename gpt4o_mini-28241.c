//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_NAME_LEN 30
#define MAX_ITEMS 5

typedef struct {
    char name[MAX_NAME_LEN];
    int strength;
    int health;
} Player;

typedef struct {
    char description[100];
    int id;
    int enemy_strength;
} Room;

typedef struct {
    char name[MAX_NAME_LEN];
    int value;
} Item;

Room rooms[MAX_ROOMS];
Player player;
Item inventory[MAX_ITEMS];
int item_count = 0;

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].id = i + 1;
        sprintf(rooms[i].description, "This is room number %d.", rooms[i].id);
        rooms[i].enemy_strength = rand() % 20 + 1; // Random enemy strength between 1 and 20
    }
}

void initialize_player() {
    strcpy(player.name, "Hero");
    player.strength = 5;
    player.health = 100;
}

void add_item_to_inventory(const char* item_name, int value) {
    if (item_count < MAX_ITEMS) {
        strcpy(inventory[item_count].name, item_name);
        inventory[item_count].value = value;
        item_count++;
    } else {
        printf("Inventory is full! Cannot add more items.\n");
    }
}

void display_inventory() {
    printf("Your Inventory:\n");
    for (int i = 0; i < item_count; i++) {
        printf("%d. %s (Value: %d)\n", i + 1, inventory[i].name, inventory[i].value);
    }
}

void battle(Room room) {
    printf("You have encountered an enemy in %s with strength %d!\n", room.description, room.enemy_strength);
    while (player.health > 0 && room.enemy_strength > 0) {
        room.enemy_strength -= player.strength;
        printf("You attack the enemy! It has %d health left.\n", room.enemy_strength);
        
        if (room.enemy_strength > 0) {
            player.health -= room.enemy_strength / 2;
            printf("The enemy retaliates! You have %d health left.\n", player.health);
        }
    }

    if (player.health <= 0) {
        printf("You have been defeated!\n");
        exit(0);
    } else {
        printf("You defeated the enemy! You can continue exploring.\n");
    }
}

void explore() {
    int choice;
    printf("You are in a mysterious dungeon. Choose a room to explore (1 - %d): ", MAX_ROOMS);
    scanf("%d", &choice);

    if (choice > 0 && choice <= MAX_ROOMS) {
        Room selected_room = rooms[choice - 1];
        printf("You entered %s\n", selected_room.description);
        if (rand() % 2) {
            battle(selected_room);
        } else {
            printf("The room is empty, but you found a health potion!\n");
            add_item_to_inventory("Health Potion", 10);
        }
    } else {
        printf("Invalid room selection!\n");
    }
}

void show_instructions() {
    printf("Welcome to the Dungeon Adventure!\n");
    printf("You can explore rooms, battle enemies, and collect items.\n");
    printf("1. Explore a room\n");
    printf("2. View inventory\n");
    printf("3. Exit the game\n");
}

int main() {
    srand(time(0));
    initialize_rooms();
    initialize_player();

    int game_running = 1;
    show_instructions();

    while (game_running) {
        int action;
        printf("Select an action (1 - 3): ");
        scanf("%d", &action);

        switch (action) {
            case 1:
                explore();
                break;
            case 2:
                display_inventory();
                break;
            case 3:
                printf("Exiting the game. Thanks for playing!\n");
                game_running = 0;
                break;
            default:
                printf("Invalid action! Please try again.\n");
        }
    }
    return 0;
}