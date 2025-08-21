//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_NAME_LENGTH 32
#define MAX_MATRIX_SIZE 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
    int matrix[MAX_MATRIX_SIZE][MAX_MATRIX_SIZE];
} player_t;

player_t players[MAX_PLAYERS];
int num_players = 0;

void print_matrix(int matrix[MAX_MATRIX_SIZE][MAX_MATRIX_SIZE]) {
    for (int i = 0; i < MAX_MATRIX_SIZE; i++) {
        for (int j = 0; j < MAX_MATRIX_SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    // Initialize the players
    for (int i = 0; i < MAX_PLAYERS; i++) {
        strcpy(players[i].name, "");
        players[i].score = 0;
        for (int j = 0; j < MAX_MATRIX_SIZE; j++) {
            for (int k = 0; k < MAX_MATRIX_SIZE; k++) {
                players[i].matrix[j][k] = 0;
            }
        }
    }

    // Get the number of players
    printf("How many players are playing? (1-%d) ", MAX_PLAYERS);
    scanf("%d", &num_players);
    if (num_players < 1 || num_players > MAX_PLAYERS) {
        printf("Invalid number of players. Must be between 1 and %d.\n", MAX_PLAYERS);
        return 1;
    }

    // Get the names of the players
    for (int i = 0; i < num_players; i++) {
        printf("Enter the name of player %d: ", i + 1);
        scanf("%s", players[i].name);
    }

    // Generate the matrices for each player
    for (int i = 0; i < num_players; i++) {
        printf("Generating matrix for player %s...\n", players[i].name);
        for (int j = 0; j < MAX_MATRIX_SIZE; j++) {
            for (int k = 0; k < MAX_MATRIX_SIZE; k++) {
                players[i].matrix[j][k] = rand() % 10;
            }
        }
    }

    // Print the matrices for each player
    for (int i = 0; i < num_players; i++) {
        printf("Matrix for player %s:\n", players[i].name);
        print_matrix(players[i].matrix);
        printf("\n");
    }

    // Calculate the score for each player
    for (int i = 0; i < num_players; i++) {
        int sum = 0;
        for (int j = 0; j < MAX_MATRIX_SIZE; j++) {
            for (int k = 0; k < MAX_MATRIX_SIZE; k++) {
                sum += players[i].matrix[j][k];
            }
        }
        players[i].score = sum;
    }

    // Print the scores for each player
    for (int i = 0; i < num_players; i++) {
        printf("Score for player %s: %d\n", players[i].name, players[i].score);
    }

    // Determine the winner
    int max_score = 0;
    int winner = -1;
    for (int i = 0; i < num_players; i++) {
        if (players[i].score > max_score) {
            max_score = players[i].score;
            winner = i;
        }
    }

    // Print the winner
    if (winner == -1) {
        printf("There is no winner.\n");
    } else {
        printf("The winner is %s with a score of %d.\n", players[winner].name, players[winner].score);
    }

    return 0;
}