//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEMS 5
#define MAX_ENEMIES 5
#define NAME_LEN 20
#define DESC_LEN 50

typedef struct {
    char name[NAME_LEN];
    char description[DESC_LEN];
    int health;
    int attack_power;
} Enemy;

typedef struct {
    char name[NAME_LEN];
    char description[DESC_LEN];
    int health;
    int attack_power;
} Player;

typedef struct {
    char name[NAME_LEN];
    int health_increase;
} Item;

Enemy enemies[MAX_ENEMIES];
Item items[MAX_ITEMS];
Player player;

void initialize_game() {
    // Initialize player
    strcpy(player.name, "Survivor");
    strcpy(player.description, "A lone survivor in a desolate wasteland.");
    player.health = 100;
    player.attack_power = 10;

    // Initialize enemies
    for (int i = 0; i < MAX_ENEMIES; i++) {
        sprintf(enemies[i].name, "Raider %d", i + 1);
        sprintf(enemies[i].description, "A hostile raider scavenging for supplies.");
        enemies[i].health = 50 + rand() % 51; // health between 50 and 100
        enemies[i].attack_power = 5 + rand() % 16; // attack between 5 and 20
    }

    // Initialize items
    for (int i = 0; i < MAX_ITEMS; i++) {
        sprintf(items[i].name, "Medkit %d", i + 1);
        items[i].health_increase = 15 + rand() % 21; // health increase between 15 and 35
    }
}

void display_status() {
    printf("\n=== Player Status ===\n");
    printf("Name: %s\n", player.name);
    printf("Health: %d/100\n", player.health);
    printf("=====================\n");
}

void encounter_enemy() {
    int enemy_index = rand() % MAX_ENEMIES;
    Enemy enemy = enemies[enemy_index];

    printf("\nA wild %s approaches!\n", enemy.name);
    printf("%s\n", enemy.description);
    printf("Health: %d\n", enemy.health);

    while (enemy.health > 0 && player.health > 0) {
        printf("\nYour turn!\n");
        printf("Attack the %s! (Press 'a' to attack): ", enemy.name);

        char choice;
        scanf(" %c", &choice);
        
        if (choice == 'a') {
            enemy.health -= player.attack_power;
            printf("You dealt %d damage to %s!\n", player.attack_power, enemy.name);
        }

        if (enemy.health > 0) {
            player.health -= enemy.attack_power;
            printf("The %s attacks you and deals %d damage!\n", enemy.name, enemy.attack_power);
        }
        
        display_status();
    }

    if (player.health <= 0) {
        printf("You've been defeated by the %s...\n", enemy.name);
        exit(0);
    } else {
        printf("You defeated the %s!\n", enemy.name);
    }
}

void find_item() {
    int item_index = rand() % MAX_ITEMS;
    Item item = items[item_index];
    
    printf("\nYou found a %s!\n", item.name);
    printf("Description: A first aid kit that restores health.\n");

    printf("You use the %s and restore %d health!\n", item.name, item.health_increase);
    player.health += item.health_increase;

    if (player.health > 100) {
        player.health = 100; // health cannot exceed 100.
    }
    
    display_status();
}

int main() {
    srand(time(0)); // Seed for random number generation
    initialize_game();
    
    printf("=== Welcome to Wasteland Survivor ===\n");
    printf("%s\n", player.description);
    display_status();

    char command[20];

    while (player.health > 0) {
        printf("Enter 'explore' to find enemies or items, or 'exit' to quit: ");
        scanf("%s", command);

        if (strcmp(command, "explore") == 0) {
            int encounter_type = rand() % 2; // 0 for enemy, 1 for item
            if (encounter_type == 0) {
                encounter_enemy();
            } else {
                find_item();
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Thanks for playing! Survive on!\n");
            break;
        } else {
            printf("Invalid command! Please try again.\n");
        }
    }
    
    return 0;
}