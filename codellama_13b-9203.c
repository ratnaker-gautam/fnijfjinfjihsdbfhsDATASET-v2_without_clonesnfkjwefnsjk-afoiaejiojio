//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 5
#define MAX_NUMBERS 15

// Define the struct for a Bingo card
typedef struct {
    int numbers[MAX_NUMBERS];
    int marked[MAX_NUMBERS];
    int is_winner;
} BingoCard;

// Function to create a Bingo card with random numbers
void create_card(BingoCard *card) {
    int i;
    for (i = 0; i < MAX_NUMBERS; i++) {
        card->numbers[i] = rand() % 15 + 1;
        card->marked[i] = 0;
    }
    card->is_winner = 0;
}

// Function to print a Bingo card
void print_card(BingoCard *card) {
    int i;
    for (i = 0; i < MAX_NUMBERS; i++) {
        if (card->marked[i]) {
            printf("[X] ");
        } else {
            printf("[ ] ");
        }
        printf("%d ", card->numbers[i]);
        if ((i + 1) % 5 == 0) {
            printf("\n");
        }
    }
}

// Function to check if a Bingo card has won
void check_winner(BingoCard *card) {
    int i, j;
    for (i = 0; i < MAX_NUMBERS; i++) {
        if (card->marked[i]) {
            for (j = 0; j < MAX_NUMBERS; j++) {
                if (card->numbers[i] == card->numbers[j] && card->marked[j]) {
                    card->is_winner = 1;
                    break;
                }
            }
            if (card->is_winner) {
                break;
            }
        }
    }
}

// Function to mark a number on a Bingo card
void mark_number(BingoCard *card, int number) {
    int i;
    for (i = 0; i < MAX_NUMBERS; i++) {
        if (card->numbers[i] == number) {
            card->marked[i] = 1;
            break;
        }
    }
    check_winner(card);
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Create 5 Bingo cards with random numbers
    BingoCard cards[MAX_CARDS];
    int i;
    for (i = 0; i < MAX_CARDS; i++) {
        create_card(&cards[i]);
    }

    // Print the Bingo cards
    for (i = 0; i < MAX_CARDS; i++) {
        print_card(&cards[i]);
    }

    // Mark a number on each card
    for (i = 0; i < MAX_CARDS; i++) {
        mark_number(&cards[i], 7);
    }

    // Check if any card has won
    for (i = 0; i < MAX_CARDS; i++) {
        if (cards[i].is_winner) {
            printf("Card %d has won!\n", i);
            break;
        }
    }

    return 0;
}