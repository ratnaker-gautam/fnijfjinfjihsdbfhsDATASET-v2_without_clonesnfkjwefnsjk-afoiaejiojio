//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int number;
    int marked;
} Square;

typedef struct {
    Square squares[5][5];
    int rows_marked[5];
    int cols_marked[5];
} Card;

void print_card(Card *card) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%2d ", card->squares[i][j].number);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    // Create a deck of numbers
    int deck[50];
    for (int i = 0; i < 50; i++) {
        deck[i] = i + 1;
    }

    // Shuffle the deck
    for (int i = 0; i < 50; i++) {
        int r = rand() % 50;
        int temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }

    // Create a bingo card
    Card card;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            card.squares[i][j].number = deck[i * 5 + j];
            card.squares[i][j].marked = 0;
        }
    }

    // Print the bingo card
    print_card(&card);

    // Draw numbers until someone wins
    int drawn_numbers[50];
    int drawn_count = 0;
    while (drawn_count < 50) {
        // Draw a number
        int number = deck[drawn_count++];

        // Mark the number on the card
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                if (card.squares[i][j].number == number) {
                    card.squares[i][j].marked = 1;
                }
            }
        }

        // Check for a winner
        int rows_marked = 0;
        int cols_marked = 0;
        for (int i = 0; i < 5; i++) {
            rows_marked = card.rows_marked[i] = card.rows_marked[i] + 1;
            cols_marked = card.cols_marked[i] = card.cols_marked[i] + 1;
        }

        if (rows_marked == 5 || cols_marked == 5) {
            printf("Bingo!\n");
            break;
        }
    }

    return 0;
}