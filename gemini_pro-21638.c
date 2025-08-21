//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants for the game
#define MAP_WIDTH 80
#define MAP_HEIGHT 50
#define PLAYER_STARTING_X 40
#define PLAYER_STARTING_Y 25
#define NUMBER_OF_MONSTERS 10

// Structure to represent a player
typedef struct {
    int x;
    int y;
    int health;
    int attack;
} Player;

// Structure to represent a monster
typedef struct {
    int x;
    int y;
    int health;
    int attack;
} Monster;

// Function to initialize the game
void initialize_game(Player *player, Monster *monsters) {
    // Initialize the player
    player->x = PLAYER_STARTING_X;
    player->y = PLAYER_STARTING_Y;
    player->health = 100;
    player->attack = 10;

    // Initialize the monsters
    for (int i = 0; i < NUMBER_OF_MONSTERS; i++) {
        monsters[i].x = rand() % MAP_WIDTH;
        monsters[i].y = rand() % MAP_HEIGHT;
        monsters[i].health = 100;
        monsters[i].attack = 10;
    }
}

// Function to move the player
void move_player(Player *player, char direction) {
    switch (direction) {
        case 'w':
            player->y--;
            break;
        case 's':
            player->y++;
            break;
        case 'a':
            player->x--;
            break;
        case 'd':
            player->x++;
            break;
    }
}

// Function to check if the player has won the game
int check_win(Player *player, Monster *monsters) {
    // Check if all the monsters are dead
    for (int i = 0; i < NUMBER_OF_MONSTERS; i++) {
        if (monsters[i].health > 0) {
            return 0;
        }
    }

    // If all the monsters are dead, the player has won
    return 1;
}

// Function to check if the player has lost the game
int check_loss(Player *player) {
    // Check if the player's health is 0
    if (player->health <= 0) {
        return 1;
    }

    // If the player's health is not 0, the player has not lost
    return 0;
}

// Function to attack a monster
void attack_monster(Player *player, Monster *monster) {
    // Reduce the monster's health by the player's attack
    monster->health -= player->attack;

    // If the monster's health is 0, the player kills the monster
    if (monster->health <= 0) {
        // Move the monster off the map
        monster->x = -1;
        monster->y = -1;
    }
}

// Function to attack the player
void attack_player(Player *player, Monster *monster) {
    // Reduce the player's health by the monster's attack
    player->health -= monster->attack;
}

// Function to print the game map
void print_map(Player *player, Monster *monsters) {
    // Clear the screen
    system("clear");

    // Print the map
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            // If the player is at this location, print the player
            if (player->x == x && player->y == y) {
                printf("@");
            }
            // If a monster is at this location, print the monster
            else if (monsters[0].x == x && monsters[0].y == y) {
                printf("M");
            }
            // Otherwise, print a blank space
            else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a player and an array of monsters
    Player player;
    Monster monsters[NUMBER_OF_MONSTERS];

    // Initialize the game
    initialize_game(&player, monsters);

    // Main game loop
    while (1) {
        // Print the game map
        print_map(&player, monsters);

        // Check if the player has won
        if (check_win(&player, monsters)) {
            printf("You win!\n");
            break;
        }

        // Check if the player has lost
        if (check_loss(&player)) {
            printf("You lose!\n");
            break;
        }

        // Get the player's input
        char direction;
        scanf(" %c", &direction);

        // Move the player
        move_player(&player, direction);

        // Check if the player has encountered a monster
        for (int i = 0; i < NUMBER_OF_MONSTERS; i++) {
            if (player.x == monsters[i].x && player.y == monsters[i].y) {
                // Attack the monster
                attack_monster(&player, &monsters[i]);

                // If the monster is dead, move it off the map
                if (monsters[i].health <= 0) {
                    monsters[i].x = -1;
                    monsters[i].y = -1;
                }
            }
        }

        // Check if the monsters have attacked the player
        for (int i = 0; i < NUMBER_OF_MONSTERS; i++) {
            if (player.x == monsters[i].x && player.y == monsters[i].y) {
                // Attack the player
                attack_player(&player, &monsters[i]);
            }
        }
    }

    return 0;
}