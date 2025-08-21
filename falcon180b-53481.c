//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 100

// Function to initialize the bingo cards
void init_cards(int cards[MAX_CARDS][5]) {
    int i, j;
    for (i = 0; i < MAX_CARDS; i++) {
        for (j = 0; j < 5; j++) {
            cards[i][j] = rand() % 75 + 1;
        }
    }
}

// Function to print a bingo card
void print_card(int card[5]) {
    int i;
    for (i = 0; i < 5; i++) {
        printf("%d ", card[i]);
    }
    printf("\n");
}

// Function to check if a card has won
int check_win(int card[5], int called_numbers[75]) {
    int i, j;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 75; j++) {
            if (card[i] == called_numbers[j]) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to call a number
void call_number(int num) {
    printf("Called number: %d\n", num);
}

int main() {
    srand(time(NULL));
    int cards[MAX_CARDS][5];
    init_cards(cards);
    int called_numbers[75] = {0};
    int num_cards_won = 0;
    int i, j;

    // Loop until there is a winner
    while (num_cards_won < MAX_CARDS) {
        for (i = 0; i < 75; i++) {
            if (called_numbers[i] == 0) {
                call_number(i + 1);
                called_numbers[i] = 1;
            }
        }

        // Check if any cards have won
        for (i = 0; i < MAX_CARDS; i++) {
            if (check_win(cards[i], called_numbers)) {
                printf("Card %d has won!\n", i + 1);
                num_cards_won++;
                break;
            }
        }
    }

    return 0;
}