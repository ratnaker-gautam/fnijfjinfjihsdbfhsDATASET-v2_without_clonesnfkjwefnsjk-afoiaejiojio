//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

#define MAX_NAME_LENGTH 32
#define MAX_ITEMS 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int attack;
    int defense;
    int speed;
    int intelligence;
} character;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} item;

typedef struct {
    character player;
    item inventory[MAX_ITEMS];
    int num_items;
} player_data;

void print_player_data(player_data* player) {
    printf("Name: %s\n", player->player.name);
    printf("Health: %d\n", player->player.health);
    printf("Attack: %d\n", player->player.attack);
    printf("Defense: %d\n", player->player.defense);
    printf("Speed: %d\n", player->player.speed);
    printf("Intelligence: %d\n", player->player.intelligence);
    printf("Inventory:\n");
    for (int i = 0; i < player->num_items; i++) {
        printf(" - %s (%d)\n", player->inventory[i].name, player->inventory[i].quantity);
    }
}

void generate_player_data(player_data* player) {
    // Generate a random name
    char* names[] = {"Bob", "Alice", "Joe", "Jane", "Bill", "Susan", "John", "Mary", "Tom", "Sarah"};
    int random_name_index = rand() % 10;
    strcpy(player->player.name, names[random_name_index]);

    // Generate random stats
    player->player.health = rand() % 100;
    player->player.attack = rand() % 100;
    player->player.defense = rand() % 100;
    player->player.speed = rand() % 100;
    player->player.intelligence = rand() % 100;

    // Generate a random inventory
    char* items[] = {"Sword", "Shield", "Potion", "Scroll", "Key", "Coin", "Gem", "Ring", "Amulet", "Armor"};
    for (int i = 0; i < MAX_ITEMS; i++) {
        int random_item_index = rand() % 10;
        strcpy(player->inventory[i].name, items[random_item_index]);
        player->inventory[i].quantity = rand() % 10;
    }

    player->num_items = MAX_ITEMS;
}

void print_game_intro() {
    printf("Welcome to the Adventure Game!\n");
    printf("You are about to embark on an epic journey filled with danger and excitement.\n");
    printf("You will create a character and explore a world full of challenges and rewards.\n");
    printf("Are you ready to begin?\n");
    printf("Press any key to continue...");
    getchar();
}

void print_game_over() {
    printf("Game over!\n");
    printf("Thank you for playing!\n");
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Print the game intro
    print_game_intro();

    // Generate the player data
    player_data player;
    generate_player_data(&player);

    // Print the player data
    print_player_data(&player);

    // Game loop
    bool game_over = false;
    while (!game_over) {
        // Get the player's input
        char input = getchar();

        // Process the player's input
        switch (input) {
            case 'w':
                // Move the player north
                printf("You move north.\n");
                break;
            case 's':
                // Move the player south
                printf("You move south.\n");
                break;
            case 'a':
                // Move the player west
                printf("You move west.\n");
                break;
            case 'd':
                // Move the player east
                printf("You move east.\n");
                break;
            case 'i':
                // Open the inventory
                printf("You open your inventory.\n");
                print_player_data(&player);
                break;
            case 'q':
                // Quit the game
                game_over = true;
                break;
            default:
                // Print an error message
                printf("Invalid input.\n");
                break;
        }
    }

    // Print the game over message
    print_game_over();

    return 0;
}