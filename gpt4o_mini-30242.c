//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define PLAYERS 2

typedef struct {
    char name[30];
    int score;
} Player;

typedef struct {
    int grid[SIZE][SIZE];
} GameBoard;

void initializeBoard(GameBoard *board) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board->grid[i][j] = 0;
        }
    }
}

void printBoard(GameBoard *board) {
    printf("\nCurrent Game Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%2d ", board->grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void placeRandomNumbers(GameBoard *board) {
    srand(time(0));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board->grid[i][j] = (rand() % 10) + 1; // Fill with numbers 1-10
        }
    }
}

void takeTurn(Player *player, GameBoard *board) {
    int x, y;
    printf("%s's turn! Please enter coordinates (row and column): ", player->name);
    scanf("%d %d", &x, &y);
    
    if(x >= 0 && x < SIZE && y >= 0 && y < SIZE && board->grid[x][y] != 0) {
        player->score += board->grid[x][y];
        printf("You scored %d points!\n", board->grid[x][y]);
        board->grid[x][y] = 0; // Clear the value after scoring
    } else {
        printf("Invalid coordinates or already taken! Try again.\n");
        takeTurn(player, board); // Recursion until valid input
    }
}

void initializePlayers(Player *players) {
    for (int i = 0; i < PLAYERS; i++) {
        printf("Enter name for Player %d: ", i + 1);
        scanf("%s", players[i].name);
        players[i].score = 0;
    }
}

int main() {
    GameBoard board;
    Player players[PLAYERS];
    initializeBoard(&board);
    initializePlayers(players);
    placeRandomNumbers(&board);
    
    int rounds = 5; // Total rounds
    for (int i = 0; i < rounds; i++) {
        for (int j = 0; j < PLAYERS; j++) {
            printBoard(&board);
            takeTurn(&players[j], &board);
        }
    }
    
    printf("Final Scores:\n");
    for (int i = 0; i < PLAYERS; i++) {
        printf("%s: %d points\n", players[i].name, players[i].score);
    }
    
    // Determine winner
    if(players[0].score > players[1].score) {
        printf("%s wins!\n", players[0].name);
    } else if(players[0].score < players[1].score) {
        printf("%s wins!\n", players[1].name);
    } else {
        printf("It's a tie!\n");
    }
    
    return 0;
}