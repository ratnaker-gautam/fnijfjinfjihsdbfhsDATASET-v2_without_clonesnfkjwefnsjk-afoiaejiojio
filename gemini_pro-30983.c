//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the Bingo card size
#define CARD_SIZE 5

// Define the number of rows and columns in the Bingo card
#define NUM_ROWS 5
#define NUM_COLS 5

// Create a data structure to represent a Bingo card
typedef struct BingoCard {
    int numbers[CARD_SIZE][CARD_SIZE];
    int marked[CARD_SIZE][CARD_SIZE];
} BingoCard;

// Create a data structure to represent the Bingo game
typedef struct BingoGame {
    BingoCard cards[4];    // Array of Bingo cards
    int numbers[75];    // Array of Bingo numbers
    int current_number;    // Current Bingo number
} BingoGame;

// Function to initialize the Bingo game
void init_game(BingoGame *game) {
    // Initialize the Bingo numbers
    for (int i = 0; i < 75; i++) {
        game->numbers[i] = i + 1;
    }

    // Initialize the Bingo cards
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            for (int k = 0; k < CARD_SIZE; k++) {
                // Generate a random number between 1 and 75
                int number = rand() % 75 + 1;

                // Check if the number has already been used
                while (game->cards[i].numbers[j][k] == number) {
                    number = rand() % 75 + 1;
                }

                // Set the number on the Bingo card
                game->cards[i].numbers[j][k] = number;

                // Initialize the marked status to false
                game->cards[i].marked[j][k] = 0;
            }
        }
    }

    // Set the current Bingo number to -1
    game->current_number = -1;
}

// Function to draw a Bingo number
void draw_number(BingoGame *game) {
    // Generate a random number between 0 and 74
    int index = rand() % 75;

    // Set the current Bingo number
    game->current_number = game->numbers[index];

    // Remove the number from the array of Bingo numbers
    for (int i = index; i < 74; i++) {
        game->numbers[i] = game->numbers[i + 1];
    }
}

// Function to mark a number on a Bingo card
void mark_number(BingoCard *card, int number) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card->numbers[i][j] == number) {
                card->marked[i][j] = 1;
            }
        }
    }
}

// Function to check if a Bingo card has won
int check_win(BingoCard *card) {
    // Check for horizontal wins
    for (int i = 0; i < CARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card->marked[i][j]) {
                count++;
            }
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check for vertical wins
    for (int j = 0; j < CARD_SIZE; j++) {
        int count = 0;
        for (int i = 0; i < CARD_SIZE; i++) {
            if (card->marked[i][j]) {
                count++;
            }
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check for diagonal wins
    int count1 = 0;
    int count2 = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
        if (card->marked[i][i]) {
            count1++;
        }
        if (card->marked[i][CARD_SIZE - 1 - i]) {
            count2++;
        }
    }
    if (count1 == CARD_SIZE || count2 == CARD_SIZE) {
        return 1;
    }

    // No win yet
    return 0;
}

// Function to print a Bingo card
void print_card(BingoCard *card) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card->marked[i][j]) {
                printf(" X ");
            } else {
                printf(" %d ", card->numbers[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to play the Bingo game
void play_game(BingoGame *game) {
    // Initialize the game
    init_game(game);

    // Loop until a winner is found
    while (1) {
        // Draw a Bingo number
        draw_number(game);

        // Mark the number on each Bingo card
        for (int i = 0; i < 4; i++) {
            mark_number(&game->cards[i], game->current_number);
        }

        // Check if any Bingo card has won
        for (int i = 0; i < 4; i++) {
            if (check_win(&game->cards[i])) {
                // Print the winning Bingo card
                printf("Player %d wins!\n", i + 1);
                print_card(&game->cards[i]);

                // Exit the game
                return;
            }
        }

        // Print the current Bingo number
        printf("Current number: %d\n", game->current_number);

        // Print each Bingo card
        for (int i = 0; i < 4; i++) {
            printf("Player %d:\n", i + 1);
            print_card(&game->cards[i]);
            printf("\n");
        }
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a Bingo game
    BingoGame game;

    // Play the Bingo game
    play_game(&game);

    return 0;
}