//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Representing a card
typedef struct card {
    int number;
    char suit;
    int is_flipped;
} card_t;

// Representing the game board
typedef struct board {
    card_t cards[16];
    int flipped_count;
    int matched_count;
} board_t;

// Function to initialize the game board
void init_board(board_t *board) {
    // Populating the board with unique numbers and suits
    int numbers[16] = {1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8};
    char suits[4] = {'S', 'H', 'D', 'C'};
    for (int i = 0; i < 16; i++) {
        board->cards[i].number = numbers[i / 2];
        board->cards[i].suit = suits[i % 4];
        board->cards[i].is_flipped = 0;
    }

    // Shuffling the board
    srand(time(NULL));
    for (int i = 0; i < 16; i++) {
        int j = rand() % 16;
        card_t temp = board->cards[i];
        board->cards[i] = board->cards[j];
        board->cards[j] = temp;
    }

    // Initializing the flipped and matched counts
    board->flipped_count = 0;
    board->matched_count = 0;
}

// Function to print the game board
void print_board(board_t *board) {
    printf("  1   2   3   4\n");
    printf("________________\n");
    for (int i = 0; i < 16; i++) {
        if (board->cards[i].is_flipped) {
            printf("| %d%c ", board->cards[i].number, board->cards[i].suit);
        } else {
            printf("| -- ");
        }
        if ((i + 1) % 4 == 0) {
            printf("|\n");
            if (i != 15) {
                printf("________________\n");
            }
        }
    }
    printf("\n");
}

// Function to flip a card
void flip_card(board_t *board, int card_index) {
    if (!board->cards[card_index].is_flipped) {
        board->cards[card_index].is_flipped = 1;
        board->flipped_count++;
    }
}

// Function to check if two cards match
int cards_match(card_t card1, card_t card2) {
    return card1.number == card2.number && card1.suit == card2.suit;
}

// Function to handle a player's turn
void player_turn(board_t *board) {
    // Getting the indices of the cards to flip
    int card1_index, card2_index;
    printf("Enter the indices of two cards to flip (e.g. 1 3): ");
    scanf("%d %d", &card1_index, &card2_index);
    card1_index--;
    card2_index--;

    // Flipping the cards
    flip_card(board, card1_index);
    flip_card(board, card2_index);

    // Checking if the cards match
    if (cards_match(board->cards[card1_index], board->cards[card2_index])) {
        printf("Cards match!\n");
        board->matched_count++;
    } else {
        printf("Cards don't match!\n");
        board->cards[card1_index].is_flipped = 0;
        board->cards[card2_index].is_flipped = 0;
    }
}

// Function to check if the game is over
int is_game_over(board_t *board) {
    return board->matched_count == 8;
}

// Main function
int main() {
    // Introspection: So here we are, ready to embark on a journey of memory and luck. Let's set the stage for our grand Memory Game!

    // Creating the game board
    board_t board;
    init_board(&board);

    // Introspection: The board has been meticulously crafted, each card holding its unique identity, waiting to be unveiled.

    // Main game loop
    while (!is_game_over(&board)) {
        // Introspection: The moment you've been waiting for! Time to put your memory skills to the test.

        // Printing the game board
        print_board(&board);

        // Getting the player's turn
        player_turn(&board);

        // Introspection: Cards flipped, fates revealed. Did you make a match or is the game playing with your mind?

        // Checking if the game is over
        if (is_game_over(&board)) {
            printf("Congratulations! You won the game.\n");
        }
    }

    return 0;
}