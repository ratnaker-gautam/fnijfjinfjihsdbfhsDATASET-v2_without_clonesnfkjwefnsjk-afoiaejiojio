//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: Claude Shannon
// Bingo Simulator in Claude Shannon style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define BINGO_CARD_SIZE 5

// function to generate a random number between 1 and 15
int get_random_number(void) {
    return rand() % 15 + 1;
}

// function to generate a random Bingo card
void generate_bingo_card(int card[BINGO_CARD_SIZE][BINGO_CARD_SIZE]) {
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        for (int j = 0; j < BINGO_CARD_SIZE; j++) {
            card[i][j] = get_random_number();
        }
    }
}

// function to check if a number is on a Bingo card
int check_bingo(int card[BINGO_CARD_SIZE][BINGO_CARD_SIZE], int num) {
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        for (int j = 0; j < BINGO_CARD_SIZE; j++) {
            if (card[i][j] == num) {
                return 1;
            }
        }
    }
    return 0;
}

// function to play a game of Bingo
void play_bingo(void) {
    int card[BINGO_CARD_SIZE][BINGO_CARD_SIZE];
    generate_bingo_card(card);

    // print the Bingo card
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        for (int j = 0; j < BINGO_CARD_SIZE; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }

    // generate random numbers until a Bingo is called
    while (1) {
        int num = get_random_number();
        if (check_bingo(card, num)) {
            printf("BINGO! You called %d\n", num);
            break;
        }
    }
}

int main(void) {
    // set the random seed
    srand(time(NULL));

    // play multiple games of Bingo
    for (int i = 0; i < BINGO_SIZE; i++) {
        printf("Game %d:\n", i + 1);
        play_bingo();
    }

    return 0;
}