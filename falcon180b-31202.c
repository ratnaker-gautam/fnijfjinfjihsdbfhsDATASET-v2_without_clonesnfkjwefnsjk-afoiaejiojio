//Falcon-180B DATASET v1.0 Category: Text-Based Adventure Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variables
int player_health = 100;
int player_attack = 10;
int enemy_health = 50;
int enemy_attack = 5;

// Function prototypes
void start_game();
void display_menu();
void move_player(int direction);
void attack_enemy();
void enemy_attack_player();
void game_over();

// Main function
int main() {
    srand(time(0));
    start_game();
    return 0;
}

// Start the game
void start_game() {
    printf("Welcome to the Text-Based Adventure Game!\n");
    printf("You are in a dungeon filled with enemies.\n");
    printf("Your goal is to survive as long as possible.\n");
    printf("Use the arrow keys to move and press space to attack.\n");
    printf("Good luck!\n");
}

// Display the menu
void display_menu() {
    printf("Health: %d\n", player_health);
    printf("Attack: %d\n", player_attack);
    printf("Enemy Health: %d\n", enemy_health);
    printf("Enemy Attack: %d\n", enemy_attack);
}

// Move the player
void move_player(int direction) {
    switch(direction) {
        case 37: // Left
            printf("You move left.\n");
            break;
        case 38: // Up
            printf("You move up.\n");
            break;
        case 39: // Right
            printf("You move right.\n");
            break;
        case 40: // Down
            printf("You move down.\n");
            break;
        default:
            printf("Invalid direction.\n");
    }
}

// Attack the enemy
void attack_enemy() {
    printf("You attack the enemy.\n");
    enemy_health -= player_attack;
    if(enemy_health <= 0) {
        printf("You killed the enemy!\n");
        enemy_health = 50;
        enemy_attack += 1;
    } else {
        printf("The enemy has %d health left.\n", enemy_health);
    }
}

// Enemy attacks the player
void enemy_attack_player() {
    printf("The enemy attacks you!\n");
    player_health -= enemy_attack;
    if(player_health <= 0) {
        printf("You died!\n");
        game_over();
    } else {
        printf("You have %d health left.\n", player_health);
    }
}

// Game over
void game_over() {
    printf("Game over.\n");
    exit(0);
}