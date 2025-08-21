//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define SIZE 25

// Function to generate a random number between 1 and SIZE
int rand_num() {
    return rand() % SIZE + 1;
}

// Function to print the bingo card
void print_card(int card[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number has already been called
int check_called(int num, int called[SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (called[i] == num) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a player has won
int check_win(int card[ROWS][COLS], int called[SIZE]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (check_called(card[i][j], called)) {
                return 1;
            }
        }
    }
    for (int i = 0; i < COLS; i++) {
        for (int j = 0; j < ROWS; j++) {
            if (check_called(card[j][i], called)) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to generate a bingo card
void generate_card(int card[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            card[i][j] = rand_num();
        }
    }
}

// Function to call a number
void call_number(int num, int called[SIZE]) {
    called[num] = 1;
}

// Function to play a game of bingo
void play_game(int card[ROWS][COLS], int called[SIZE]) {
    int player_won = 0;
    int num_called = 0;
    while (num_called < SIZE) {
        int num = rand_num();
        if (!check_called(num, called)) {
            call_number(num, called);
            num_called++;
        }
    }
    player_won = check_win(card, called);
    if (player_won) {
        printf("You win!\n");
    } else {
        printf("You lose.\n");
    }
}

int main() {
    srand(time(NULL));

    int card[ROWS][COLS];
    generate_card(card);

    int called[SIZE];
    memset(called, 0, SIZE * sizeof(int));

    int game_won = 0;
    while (!game_won) {
        play_game(card, called);
        game_won = check_win(card, called);
    }

    return 0;
}