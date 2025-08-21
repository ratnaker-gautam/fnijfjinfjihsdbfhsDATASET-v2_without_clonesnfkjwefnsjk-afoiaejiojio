//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants and Global Variables
#define BOARD_SIZE 4
#define NUM_CARDS 16
#define NUM_PAIRS 8
int board[BOARD_SIZE][BOARD_SIZE];
int flipped_cards[NUM_CARDS];
int flipped_count = 0;
int matches = 0;

// Initialize the game board
void init_board() {
    // Create a deck of cards
    int deck[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i] = i / 2;
    }

    // Shuffle the deck
    srand(time(NULL));
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % (NUM_CARDS - i);
        int temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }

    // Place the cards on the board
    int k = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = deck[k++];
        }
    }
}

// Print the game board
void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (flipped_cards[board[i][j]] == 1) {
                printf("%2d ", board[i][j]);
            } else {
                printf("## ");
            }
        }
        printf("\n");
    }
}

// Flip a card
void flip_card(int x, int y) {
    if (flipped_cards[board[x][y]] == 0) {
        flipped_cards[board[x][y]] = 1;
        flipped_count++;
    }
}

// Check for a match
int check_match() {
    if (flipped_count < 2) {
        return 0;
    }

    int first_card = flipped_cards[flipped_cards[0]];
    int second_card = flipped_cards[flipped_cards[1]];

    if (first_card == second_card) {
        matches++;
        flipped_cards[flipped_cards[0]] = 2;
        flipped_cards[flipped_cards[1]] = 2;
        flipped_count = 0;
        return 1;
    } else {
        flipped_cards[flipped_cards[0]] = 0;
        flipped_cards[flipped_cards[1]] = 0;
        flipped_count = 0;
        return 0;
    }
}

// Get the player's move
void get_move(int *x, int *y) {
    printf("Enter the coordinates of the card you want to flip (x, y): ");
    scanf("%d %d", x, y);
}

// Play the game
void play_game() {
    while (matches < NUM_PAIRS) {
        print_board();

        int x, y;
        get_move(&x, &y);

        if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) {
            printf("Invalid coordinates! Please try again.\n");
            continue;
        }

        flip_card(x, y);

        if (check_match() == 1) {
            printf("Match found!\n");
        }
    }

    print_board();
    printf("Congratulations! You found all the matches.\n");
}

int main() {
    init_board();
    play_game();

    return 0;
}