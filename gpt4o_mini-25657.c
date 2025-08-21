//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_INVENTORY 5
#define MAP_WIDTH 10
#define MAP_HEIGHT 10

typedef struct {
    char name[20];
    int health;
    int strength;
} Player;

typedef struct {
    char name[20];
    int health;
    int damage;
} Enemy;

typedef struct {
    char name[20];
    int health;
} Item;

Player player;
Enemy enemy;
Item inventory[MAX_INVENTORY];
int inventory_size = 0;
int posX, posY;

void initialize_game();
void print_map();
void move(char direction);
void encounter_enemy();
void combat();
void collect_item();
void display_inventory();

int main() {
    srand(time(NULL));
    initialize_game();
    
    char command;
    while (player.health > 0) {
        print_map();
        printf("You are at position (%d, %d). What would you like to do? (W/A/S/D to move, C to collect, I to view inventory, Q to quit): ", posX, posY);
        scanf(" %c", &command);
        
        switch (command) {
            case 'W':
            case 'w':
                move('N');
                break;
            case 'A':
            case 'a':
                move('W');
                break;
            case 'S':
            case 's':
                move('S');
                break;
            case 'D':
            case 'd':
                move('E');
                break;
            case 'C':
            case 'c':
                collect_item();
                break;
            case 'I':
            case 'i':
                display_inventory();
                break;
            case 'Q':
            case 'q':
                player.health = 0; // End game
                break;
            default:
                printf("Invalid command!\n");
                break;
        }
        
        if (rand() % 5 == 0) { // Random encounter
            encounter_enemy();
        }
        
        // Check player health
        if (player.health <= 0) {
            printf("You have died. Game over.\n");
        }
    }
    
    return 0;
}

void initialize_game() {
    strcpy(player.name, "Survivor");
    player.health = 100;
    player.strength = 10;
    posX = MAP_WIDTH / 2;
    posY = MAP_HEIGHT / 2;

    strcpy(enemy.name, "Mutant");
    enemy.health = 50;
    enemy.damage = 10;

    printf("Welcome to the Post-Apocalyptic Survival Game!\n");
}

void print_map() {
    printf("Current Map:\n");
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (i == posY && j == posX) {
                printf("P "); // Player
            } else {
                printf(". "); // Empty
            }
        }
        printf("\n");
    }
}

void move(char direction) {
    switch (direction) {
        case 'N': // North
            if (posY > 0) posY--;
            break;
        case 'S': // South
            if (posY < MAP_HEIGHT - 1) posY++;
            break;
        case 'E': // East
            if (posX < MAP_WIDTH - 1) posX++;
            break;
        case 'W': // West
            if (posX > 0) posX--;
            break;
        default:
            printf("Cannot move in that direction!\n");
            break;
    }
}

void encounter_enemy() {
    printf("An enemy appears: %s!\n", enemy.name);
    combat();
}

void combat() {
    while (player.health > 0 && enemy.health > 0) {
        printf("You attack the %s for %d damage!\n", enemy.name, player.strength);
        enemy.health -= player.strength;
        if (enemy.health > 0) {
            printf("%s attacks you for %d damage!\n", enemy.name, enemy.damage);
            player.health -= enemy.damage;
        }
        printf("Your health: %d, Enemy health: %d\n", player.health, enemy.health);
        sleep(1);
    }
    if (enemy.health <= 0) {
        printf("You defeated the %s!\n", enemy.name);
        enemy.health = 50; // Reset enemy health for next encounter
    } else {
        printf("You were defeated by the %s!\n", enemy.name);
    }
}

void collect_item() {
    if (inventory_size < MAX_INVENTORY) {
        Item newItem;
        snprintf(newItem.name, sizeof(newItem.name), "Medkit%d", rand() % 100);
        newItem.health = 20; // Heal amount
        inventory[inventory_size++] = newItem;
        printf("You have collected a %s!\n", newItem.name);
    } else {
        printf("Your inventory is full!\n");
    }
}

void display_inventory() {
    if (inventory_size == 0) {
        printf("Your inventory is empty.\n");
    } else {
        printf("Inventory:\n");
        for (int i = 0; i < inventory_size; i++) {
            printf("- %s (Heal: %d)\n", inventory[i].name, inventory[i].health);
        }
    }
}