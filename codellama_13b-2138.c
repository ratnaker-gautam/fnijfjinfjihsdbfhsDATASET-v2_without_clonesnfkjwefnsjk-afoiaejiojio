//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_BINGO_CARDS 100
#define MAX_BINGO_NUMBERS 25

// Struct to represent a bingo card
typedef struct {
    int numbers[MAX_BINGO_NUMBERS];
    int marked[MAX_BINGO_NUMBERS];
    int is_complete;
} BingoCard;

// Function to generate a random number between 1 and 75
int get_random_number() {
    return rand() % 75 + 1;
}

// Function to generate a bingo card
void generate_bingo_card(BingoCard* card) {
    for (int i = 0; i < MAX_BINGO_NUMBERS; i++) {
        card->numbers[i] = get_random_number();
        card->marked[i] = 0;
    }
}

// Function to mark a number on a bingo card
void mark_number(BingoCard* card, int number) {
    for (int i = 0; i < MAX_BINGO_NUMBERS; i++) {
        if (card->numbers[i] == number) {
            card->marked[i] = 1;
            break;
        }
    }
}

// Function to check if a bingo card is complete
int is_bingo(BingoCard* card) {
    for (int i = 0; i < MAX_BINGO_NUMBERS; i++) {
        if (card->marked[i] == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to play a round of bingo
void play_round(BingoCard* card) {
    int number;
    do {
        number = get_random_number();
        mark_number(card, number);
    } while (!is_bingo(card));
    printf("Bingo! The number was: %d\n", number);
}

// Function to play a game of bingo
void play_game(int num_cards) {
    BingoCard cards[num_cards];
    for (int i = 0; i < num_cards; i++) {
        generate_bingo_card(&cards[i]);
    }
    for (int i = 0; i < num_cards; i++) {
        play_round(&cards[i]);
    }
}

int main() {
    srand(time(NULL));
    play_game(MAX_BINGO_CARDS);
    return 0;
}