//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the bingo card dimensions
#define CARD_WIDTH 5
#define CARD_HEIGHT 5
#define read(ch) do { ch = getchar(); } while (ch == '\n')

// Define the bingo card data type
typedef struct {
    int numbers[CARD_WIDTH][CARD_HEIGHT];
    int marked[CARD_WIDTH][CARD_HEIGHT];
} BingoCard;

// Define the bingo game data type
typedef struct {
    BingoCard cards[4];
    int numbers[75];
    int numbers_drawn;
} BingoGame;

// Function to create a new bingo card
BingoCard* create_card() {
    BingoCard* card = malloc(sizeof(BingoCard));
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            card->numbers[i][j] = 0;
            card->marked[i][j] = 0;
        }
    }
    return card;
}

// Function to generate a random bingo number
int generate_number(int* numbers, int numbers_drawn) {
    int number;
    do {
        number = rand() % 75 + 1;
    } while (numbers[number] == 1);
    numbers[number] = 1;
    return number;
}

// Function to play a bingo game
void play_game(BingoGame* game) {
    int number;
    int winner = -1;
    char ch;
    // Loop until a winner is found
    while (winner == -1) {
        // Generate a random bingo number
        number = generate_number(game->numbers, game->numbers_drawn);
        game->numbers_drawn++;

        // Print the number
        printf("Number drawn: %d\n", number);

        // Check each card for a match
        for (int i = 0; i < 4 && winner == -1; i++) {
            for (int j = 0; j < CARD_WIDTH && winner == -1; j++) {
                for (int k = 0; k < CARD_HEIGHT && winner == -1; k++) {
                    if (game->cards[i].numbers[j][k] == number) {
                        game->cards[i].marked[j][k] = 1;
                        // Check if the card has a winning pattern
                        if (check_card_for_winner(&game->cards[i])) {
                            winner = i;
                            break;
                        }
                    }
                }
            }
        }
        printf("\n");
    }

    // Print the winning card
    printf("Winning card:\n");
    print_card(&game->cards[winner]);

    // Print the winning number
    printf("Winning number: %d\n", number);
    read(ch);
}

// Function to check if a card has a winning pattern
int check_card_for_winner(BingoCard* card) {
    // Check for horizontal wins
    for (int i = 0; i < CARD_WIDTH; i++) {
        int count = 0;
        for (int j = 0; j < CARD_HEIGHT; j++) {
            count += card->marked[i][j];
        }
        if (count == CARD_WIDTH) {
            return 1;
        }
    }

    // Check for vertical wins
    for (int i = 0; i < CARD_HEIGHT; i++) {
        int count = 0;
        for (int j = 0; j < CARD_WIDTH; j++) {
            count += card->marked[j][i];
        }
        if (count == CARD_HEIGHT) {
            return 1;
        }
    }

    // Check for diagonal wins
    int count1 = 0;
    for (int i = 0; i < CARD_WIDTH; i++) {
        count1 += card->marked[i][i];
    }
    if (count1 == CARD_WIDTH) {
        return 1;
    }

    int count2 = 0;
    for (int i = 0; i < CARD_WIDTH; i++) {
        count2 += card->marked[i][CARD_WIDTH - 1 - i];
    }
    if (count2 == CARD_WIDTH) {
        return 1;
    }

    // No winning pattern found
    return 0;
}

// Function to print a bingo card
void print_card(BingoCard* card) {
    for (int i = 0; i < CARD_WIDTH; i++) {
        for (int j = 0; j < CARD_HEIGHT; j++) {
            printf("%2d ", card->numbers[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Create a new bingo game
    BingoGame game;

    // Initialize the bingo numbers
    for (int i = 0; i < 75; i++) {
        game.numbers[i] = 0;
    }

    // Create the bingo cards
    for (int i = 0; i < 4; i++) {
        game.cards[i] = *create_card();
    }

    // Play the game
    play_game(&game);

    return 0;
}