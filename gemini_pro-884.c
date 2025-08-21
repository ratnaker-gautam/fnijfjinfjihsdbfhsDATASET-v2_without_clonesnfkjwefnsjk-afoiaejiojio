//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define BOARD_SIZE 4
#define MAX_PAIRS 8
#define MAX_TURNS 100

// Card types
enum CardType {
    CARD_EMPTY,
    CARD_COVERED,
    CARD_REVEALED
};

// Card struct
struct Card {
    enum CardType type;
    int value;
};

// Game board
struct GameBoard {
    struct Card cards[BOARD_SIZE][BOARD_SIZE];
};

// Function to initialize the game board
void initBoard(struct GameBoard *board) {
    // Initialize all cards to empty
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->cards[i][j].type = CARD_EMPTY;
        }
    }

    // Generate random pairs of cards
    int pairs[MAX_PAIRS * 2];
    for (int i = 0; i < MAX_PAIRS * 2; i++) {
        pairs[i] = rand() % (BOARD_SIZE * BOARD_SIZE);
    }

    // Place pairs on the board
    int index = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->cards[i][j].value = pairs[index++];
        }
    }
}

// Function to print the game board
void printBoard(struct GameBoard *board) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board->cards[i][j].type) {
                case CARD_EMPTY:
                    printf("  ");
                    break;
                case CARD_COVERED:
                    printf("## ");
                    break;
                case CARD_REVEALED:
                    printf("%d ", board->cards[i][j].value);
                    break;
            }
        }
        printf("\n");
    }
}

// Function to get a valid card selection from the user
int getCardSelection(struct GameBoard *board) {
    int row, col;
    while (1) {
        printf("Enter row and column (e.g. 0 0): ");
        scanf("%d %d", &row, &col);

        if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE) {
            if (board->cards[row][col].type == CARD_COVERED) {
                return row * BOARD_SIZE + col;
            }
        }

        printf("Invalid selection. Please try again.\n");
    }
}

// Function to check if two cards match
int cardsMatch(struct Card *card1, struct Card *card2) {
    return card1->value == card2->value;
}

// Function to play the game
void playGame(struct GameBoard *board) {
    int turns = 0;
    int pairsFound = 0;

    while (turns < MAX_TURNS && pairsFound < MAX_PAIRS) {
        // Print the game board
        printBoard(board);

        // Get the user's first card selection
        int firstCard = getCardSelection(board);

        // Get the row and column of the first card
        int firstRow = firstCard / BOARD_SIZE;
        int firstCol = firstCard % BOARD_SIZE;

        // Reveal the first card
        board->cards[firstRow][firstCol].type = CARD_REVEALED;

        // Get the user's second card selection
        int secondCard = getCardSelection(board);

        // Get the row and column of the second card
        int secondRow = secondCard / BOARD_SIZE;
        int secondCol = secondCard % BOARD_SIZE;

        // Reveal the second card
        board->cards[secondRow][secondCol].type = CARD_REVEALED;

        // Check if the two cards match
        if (cardsMatch(&board->cards[firstRow][firstCol], &board->cards[secondRow][secondCol])) {
            // Cards match!
            printf("Cards match!\n");

            // Increment the number of pairs found
            pairsFound++;
        } else {
            // Cards don't match
            printf("Cards don't match!\n");

            // Hide the cards
            board->cards[firstRow][firstCol].type = CARD_COVERED;
            board->cards[secondRow][secondCol].type = CARD_COVERED;
        }

        // Increment the number of turns
        turns++;
    }

    // Print the final game board
    printBoard(board);

    // Check if the player won
    if (pairsFound == MAX_PAIRS) {
        printf("Congratulations! You won the game!\n");
    } else {
        printf("Game over! You ran out of turns.\n");
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a game board
    struct GameBoard board;

    // Initialize the game board
    initBoard(&board);

    // Play the game
    playGame(&board);

    return 0;
}