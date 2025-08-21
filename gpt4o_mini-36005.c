//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CITY_SIZE 5
#define NUM_ITEMS 10
#define MAX_INVENTORY 5

typedef struct {
    char name[20];
    int health;
    int supplies;
} Player;

typedef struct {
    char name[20];
    int danger_level;
} Creature;

int player_inventory[MAX_INVENTORY];
int inventory_count = 0;
Player player;
Creature creatures[NUM_ITEMS];

void init_game() {
    strcpy(player.name, "Survivor");
    player.health = 100;
    player.supplies = 0;

    // Init creatures
    char *creature_names[] = {"Scavenger", "Mutant", "Raider", "Beast", "Wanderer"};
    srand(time(NULL));

    for (int i = 0; i < NUM_ITEMS; i++) {
        strcpy(creatures[i].name, creature_names[rand() % 5]);
        creatures[i].danger_level = rand() % 50 + 1; // Random danger level between 1-50
    }
}

void print_status() {
    printf("Name: %s\n", player.name);
    printf("Health: %d\n", player.health);
    printf("Supplies: %d\n", player.supplies);
    printf("Inventory: ");
    for (int i = 0; i < inventory_count; i++) {
        printf("%d ", player_inventory[i]);
    }
    printf("\n");
}

void encounter_creature() {
    int index = rand() % NUM_ITEMS;
    Creature encountered = creatures[index];
    printf("You encounter a %s with a danger level of %d!\n", encountered.name, encountered.danger_level);

    char action[10];
    printf("Do you want to [f]ight or [r]un? ");
    scanf("%s", action);

    if (strcmp(action, "f") == 0) {
        player.health -= encountered.danger_level;
        printf("You fought bravely! Your health is now %d.\n", player.health);
        if (player.health <= 0) {
            printf("You have perished in this desolate world.\n");
            exit(0);
        }
    } else if (strcmp(action, "r") == 0) {
        printf("You ran away safely!\n");
    } else {
        printf("Invalid action! You lose your turn.\n");
    }
}

void find_supplies() {
    int supplies_found = rand() % 20 + 1; // Random supplies found between 1-20
    player.supplies += supplies_found;
    printf("You found %d supplies!\n", supplies_found);
    
    if (inventory_count < MAX_INVENTORY) {
        player_inventory[inventory_count++] = supplies_found;
    } else {
        printf("Your inventory is full!\n");
    }
}

void explore() {
    int action = rand() % 2; // Randomly decide if player finds supplies or encounters a creature
    if (action == 0) {
        find_supplies();
    } else {
        encounter_creature();
    }
}

int main() {
    init_game();
    char command[20];

    printf("Welcome to the Post-Apocalyptic City!\n");
    printf("Survival is key, make your choices wisely.\n");

    while (player.health > 0) {
        print_status();
        printf("What do you want to do? [explore / exit]: ");
        scanf("%s", command);

        if (strcmp(command, "explore") == 0) {
            explore();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the game. Stay safe out there!\n");
            break;
        } else {
            printf("Invalid command!\n");
        }
    }

    return 0;
}