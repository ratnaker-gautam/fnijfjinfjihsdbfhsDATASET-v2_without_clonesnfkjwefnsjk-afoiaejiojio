//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN "\033[32m"
#define RED "\033[31m"
#define YELLOW "\033[33m"
#define RESET "\033[0m"

// bingo card
int card[5][5];

// winning combinations
int winning_combinations[10][5] = {
    {1, 2, 3, 4, 5},
    {6, 7, 8, 9, 10},
    {11, 12, 13, 14, 15},
    {16, 17, 18, 19, 20},
    {21, 22, 23, 24, 25},
    {1, 6, 11, 16, 21},
    {2, 7, 12, 17, 22},
    {3, 8, 13, 18, 23},
    {4, 9, 14, 19, 24},
    {5, 10, 15, 20, 25}
};

// initializes the bingo card
void initialize_card() {
    // seed random number generator
    srand(time(NULL));

    // generate numbers for the card
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            card[i][j] = rand() % 25 + 1;
        }
    }
}

// prints the bingo card
void print_card() {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%2d ", card[i][j]);
        }
        printf("\n");
    }
}

// checks if the card has a winning combination
int check_for_winner() {
    // check each winning combination
    for (int i = 0; i < 10; i++) {
        int count = 0;
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                if (card[j][k] == winning_combinations[i][j]) {
                    count++;
                }
            }
        }
        if (count == 5) {
            return 1;
        }
    }
    return 0;
}

// plays a round of bingo
void play_round() {
    int number;

    // get a random number
    number = rand() % 25 + 1;

    // check if the number is on the card
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0;
            }
        }
    }

    // check if the card has a winning combination
    if (check_for_winner()) {
        printf(GREEN "BINGO!\n" RESET);
    } else {
        printf(YELLOW "No winner yet...\n" RESET);
    }
}

// plays the game
void play_game() {
    initialize_card();
    print_card();

    while (!check_for_winner()) {
        play_round();
    }
}

int main() {
    play_game();
    return 0;
}