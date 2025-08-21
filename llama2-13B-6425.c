//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROW_COUNT 10
#define COL_COUNT 10
#define SQUARE_SIZE 50

typedef struct {
    char name[50];
    int score;
} player_t;

player_t players[5];

void init_players(void) {
    int i;
    for (i = 0; i < 5; i++) {
        players[i].name[0] = '\0';
        players[i].score = 0;
    }
}

void print_board(void) {
    int i, j;
    for (i = 0; i < ROW_COUNT; i++) {
        for (j = 0; j < COL_COUNT; j++) {
            if (i * COL_COUNT + j % SQUARE_SIZE == 0) {
                printf("   ");
            } else if (i * COL_COUNT + j % SQUARE_SIZE == SQUARE_SIZE - 1) {
                printf("| %c |", 'A' + j / SQUARE_SIZE);
            } else {
                printf(" %c |", 'A' + j / SQUARE_SIZE);
            }
        }
        printf("\n");
    }
}

void handle_turn(int player_num) {
    int i, j;
    char guess;

    // Print the current board
    print_board();

    // Get the player's guess
    printf("Player %d's turn! Guess a letter: ", player_num);
    scanf("%c", &guess);

    // Check if the guess is valid
    for (i = 0; i < ROW_COUNT; i++) {
        for (j = 0; j < COL_COUNT; j++) {
            if (guess == players[player_num].name[i * COL_COUNT + j]) {
                // Found a match!
                players[player_num].score++;
                printf("Player %d found the letter %c! Score: %d\n", player_num, guess, players[player_num].score);
                return;
            }
        }
    }

    // If the guess is not valid, print an error message
    printf("Invalid guess! Try again...\n");
}

int main(void) {
    srand(time(NULL));

    // Initialize the players
    init_players();

    // Print the initial board
    print_board();

    // Start the game loop
    for (int i = 0; i < 5; i++) {
        handle_turn(i);
    }

    return 0;
}