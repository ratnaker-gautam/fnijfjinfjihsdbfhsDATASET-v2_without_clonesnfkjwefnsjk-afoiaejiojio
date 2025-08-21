//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Game board dimensions
#define BOARD_WIDTH 4
#define BOARD_HEIGHT 4

// Game states
#define STATE_PLAYING 0
#define STATE_GAME_OVER 1
#define STATE_PLAYER_WIN 2

// Card types
#define CARD_TYPE_HIDDEN 0
#define CARD_TYPE_SHOWN 1
#define CARD_TYPE_MATCHED 2

// Card structure
typedef struct card {
    int type;
    int value;
} card_t;

// Game board
card_t board[BOARD_WIDTH][BOARD_HEIGHT];

// Player scores
int player1_score = 0;
int player2_score = 0;

// Current player
int current_player = 1;

// Game state
int game_state = STATE_PLAYING;

// Function to initialize the game board
void initialize_board() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a list of all possible card values
    int values[BOARD_WIDTH * BOARD_HEIGHT];
    for (int i = 0; i < BOARD_WIDTH * BOARD_HEIGHT; i++) {
        values[i] = i / 2;
    }

    // Shuffle the list of values
    for (int i = 0; i < BOARD_WIDTH * BOARD_HEIGHT; i++) {
        int j = rand() % (BOARD_WIDTH * BOARD_HEIGHT);
        int temp = values[i];
        values[i] = values[j];
        values[j] = temp;
    }

    // Assign the values to the cards on the board
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            board[i][j].type = CARD_TYPE_HIDDEN;
            board[i][j].value = values[i * BOARD_WIDTH + j];
        }
    }
}

// Function to print the game board
void print_board() {
    printf("  ");
    for (int i = 0; i < BOARD_WIDTH; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_HEIGHT; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_WIDTH; j++) {
            switch (board[i][j].type) {
                case CARD_TYPE_HIDDEN:
                    printf("## ");
                    break;
                case CARD_TYPE_SHOWN:
                    printf("%2d ", board[i][j].value);
                    break;
                case CARD_TYPE_MATCHED:
                    printf("  ");
                    break;
            }
        }
        printf("\n");
    }
}

// Function to get a card from the board
card_t get_card(int x, int y) {
    if (x < 0 || x >= BOARD_WIDTH || y < 0 || y >= BOARD_HEIGHT) {
        return (card_t) { -1, -1 };
    }

    return board[x][y];
}

// Function to check if two cards match
int cards_match(card_t card1, card_t card2) {
    return card1.value == card2.value;
}

// Function to handle a player's turn
void player_turn(int player) {
    // Get the player's input
    int x1, y1, x2, y2;
    printf("Player %d, enter the coordinates of two cards (e.g. 0 0 1 1): ", player);
    scanf("%d %d %d %d", &x1, &y1, &x2, &y2);

    // Get the cards from the board
    card_t card1 = get_card(x1, y1);
    card_t card2 = get_card(x2, y2);

    // Check if the cards are valid
    if (card1.type == CARD_TYPE_MATCHED || card2.type == CARD_TYPE_MATCHED) {
        printf("Invalid move: One of the cards is already matched.\n");
        return;
    }

    // Show the cards
    board[x1][y1].type = CARD_TYPE_SHOWN;
    board[x2][y2].type = CARD_TYPE_SHOWN;

    // Check if the cards match
    if (cards_match(card1, card2)) {
        printf("Match!\n");

        // Increment the player's score
        if (player == 1) {
            player1_score++;
        } else {
            player2_score++;
        }

        // Mark the cards as matched
        board[x1][y1].type = CARD_TYPE_MATCHED;
        board[x2][y2].type = CARD_TYPE_MATCHED;

        // Check if the game is over
        if (player1_score + player2_score == BOARD_WIDTH * BOARD_HEIGHT / 2) {
            game_state = STATE_GAME_OVER;

            if (player1_score > player2_score) {
                game_state = STATE_PLAYER_WIN;
            } else if (player2_score > player1_score) {
                game_state = STATE_PLAYER_WIN;
            }
        }
    } else {
        printf("No match.\n");

        // Hide the cards
        board[x1][y1].type = CARD_TYPE_HIDDEN;
        board[x2][y2].type = CARD_TYPE_HIDDEN;

        // Switch to the next player
        current_player = 3 - current_player;
    }
}

// Main game loop
int main() {
    // Initialize the game board
    initialize_board();

    // Print the game board
    print_board();

    // Main game loop
    while (game_state == STATE_PLAYING) {
        // Get the current player's input
        player_turn(current_player);

        // Print the game board
        print_board();
    }

    // Game over
    if (game_state == STATE_GAME_OVER) {
        printf("Game over!\n");
    } else if (game_state == STATE_PLAYER_WIN) {
        printf("Player %d wins!\n", current_player);
    }

    return 0;
}