//MISTRAL-7B DATASET v1.0 Category: Terminal Based Game ; Style: Ada Lovelace
/*
* A Daemon's Lament: A Game of Mystery and Intrigue
*
* Developed by Lady Ada Lovelace, 1851
*
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_NAME_LEN 20
#define NUM_PLAYERS 4

/*
* Struct to represent a player
*/
typedef struct Player {
    char name[MAX_NAME_LEN];
    int score;
} Player;

/*
* Global variables
*/
Player players[NUM_PLAYERS];
int current_player;

/*
* Function to generate a random number between min and max
*/
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

/*
* Function to print the current player's name and score
*/
void print_player() {
    printf("\nPlayer %s: Score %d\n", players[current_player].name, players[current_player].score);
}

/*
* Function to roll the dice and update the player's score
*/
void roll_dice() {
    int roll = rand_num(1, 6);
    printf("Rolled a %d\n", roll);
    players[current_player].score += roll;
}

/*
* Function to advance to the next player
*/
void next_player() {
    current_player = (current_player + 1) % NUM_PLAYERS;
}

/*
* Function to print the current player's turn
*/
void player_turn() {
    print_player();
    roll_dice();
    next_player();
}

/*
* Main function
*/
int main() {
    srand(time(NULL));

    /*
    * Initialize players
    */
    for (int i = 0; i < NUM_PLAYERS; i++) {
        strcpy(players[i].name, "");
        players[i].score = 0;
    }

    /*
    * Set initial player
    */
    current_player = 0;

    /*
    * Game loop
    */
    int game_over = 0;
    while (!game_over) {
        player_turn();

        /*
        * Check if any player has reached the winning score
        */
        int winning_player = -1;
        for (int i = 0; i < NUM_PLAYERS; i++) {
            if (players[i].score >= 100) {
                winning_player = i;
                game_over = 1;
                break;
            }
        }

        /*
        * If a player has won, print the winner
        */
        if (game_over) {
            printf("\nPlayer %s has won!\n", players[winning_player].name);
            break;
        }
    }

    return 0;
}