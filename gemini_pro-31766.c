//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 4
#define NUM_PAIRS 8
#define MAX_ATTEMPTS 100

// Card struct to represent a card on the board
typedef struct {
    int value;
    int flipped;
} Card;

// Board struct to represent the game board
typedef struct {
    Card cards[BOARD_SIZE][BOARD_SIZE];
    int num_flips;
} Board;

// Function to initialize the game board
void init_board(Board *board) {
    // Reset the number of flips
    board->num_flips = 0;

    // Generate a random sequence of values for the cards
    int values[NUM_PAIRS * 2];
    for (int i = 0; i < NUM_PAIRS * 2; i++) {
        values[i] = rand() % NUM_PAIRS;
    }

    // Shuffle the values
    for (int i = 0; i < NUM_PAIRS * 2; i++) {
        int j = rand() % (NUM_PAIRS * 2);
        int temp = values[i];
        values[i] = values[j];
        values[j] = temp;
    }

    // Assign the values to the cards on the board
    int index = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->cards[i][j].value = values[index];
            board->cards[i][j].flipped = 0;
            index++;
        }
    }
}

// Function to print the game board
void print_board(Board *board) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->cards[i][j].flipped) {
                printf("%2d ", board->cards[i][j].value);
            } else {
                printf("XX ");
            }
        }
        printf("\n");
    }
}

// Function to get a valid move from the player
int get_move(Board *board) {
    int move;

    do {
        printf("Enter a move (row,column): ");
        scanf("%d,%d", &move, &move);
    } while (move < 0 || move >= BOARD_SIZE || board->cards[move][move].flipped);

    return move;
}

// Function to check if two cards match
int cards_match(Card *card1, Card *card2) {
    return card1->value == card2->value;
}

// Function to play the game
void play_game(Board *board) {
    int attempts = 0;
    int matches = 0;

    while (attempts < MAX_ATTEMPTS && matches < NUM_PAIRS) {
        // Get the first card
        int move1 = get_move(board);
        board->cards[move1][move1].flipped = 1;
        board->num_flips++;

        // Get the second card
        int move2 = get_move(board);
        board->cards[move2][move2].flipped = 1;
        board->num_flips++;

        // Check if the cards match
        if (cards_match(&board->cards[move1][move1], &board->cards[move2][move2])) {
            printf("Match!\n");
            matches++;
        } else {
            printf("No match. Try again.\n");
            board->cards[move1][move1].flipped = 0;
            board->cards[move2][move2].flipped = 0;
        }

        attempts++;
        print_board(board);
    }

    if (matches == NUM_PAIRS) {
        printf("Congratulations! You won the game in %d attempts.\n", attempts);
    } else {
        printf("Game over. You ran out of attempts.\n");
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the game board
    Board board;
    init_board(&board);

    // Print the initial game board
    print_board(&board);

    // Play the game
    play_game(&board);

    return 0;
}