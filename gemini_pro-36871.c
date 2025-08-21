//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the dimensions of the game board
#define BOARD_WIDTH 4
#define BOARD_HEIGHT 4

// Define the number of pairs of cards to be used in the game
#define NUM_PAIRS 8

// Define the characters to be used on the cards
char card_chars[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};

// Define the game state
enum GameState {
    SETUP,
    PLAYING,
    GAME_OVER
};

// Define the card structure
struct Card {
    char character;
    int is_flipped;
    int is_matched;
};

// Define the game board
struct Card board[BOARD_WIDTH][BOARD_HEIGHT];

// Define the current game state
enum GameState game_state;

// Define the player's score
int score;

// Define the function to initialize the game board
void initialize_board() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a list of all the card characters
    char characters[NUM_PAIRS * 2];
    for (int i = 0; i < NUM_PAIRS; i++) {
        characters[i] = card_chars[i];
        characters[i + NUM_PAIRS] = card_chars[i];
    }

    // Shuffle the list of card characters
    for (int i = 0; i < NUM_PAIRS * 2; i++) {
        int j = rand() % (NUM_PAIRS * 2);
        char temp = characters[i];
        characters[i] = characters[j];
        characters[j] = temp;
    }

    // Place the card characters on the game board
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            board[i][j].character = characters[i * BOARD_WIDTH + j];
            board[i][j].is_flipped = 0;
            board[i][j].is_matched = 0;
        }
    }
}

// Define the function to print the game board
void print_board() {
    printf("\n");
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            if (board[i][j].is_flipped) {
                printf(" %c ", board[i][j].character);
            } else {
                printf(" # ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Define the function to flip a card
void flip_card(int x, int y) {
    if (x < 0 || x >= BOARD_WIDTH || y < 0 || y >= BOARD_HEIGHT) {
        printf("Invalid coordinates.\n");
        return;
    }

    if (board[x][y].is_flipped || board[x][y].is_matched) {
        return;
    }

    board[x][y].is_flipped = 1;
}

// Define the function to check if two cards match
int cards_match(struct Card card1, struct Card card2) {
    return card1.character == card2.character;
}

// Define the function to check if the game is over
int is_game_over() {
    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            if (!board[i][j].is_matched) {
                return 0;
            }
        }
    }
    return 1;
}

// Define the main game loop
void game_loop() {
    while (game_state != GAME_OVER) {
        print_board();

        printf("Enter the coordinates of the first card (x, y): ");
        int x1, y1;
        scanf("%d %d", &x1, &y1);

        flip_card(x1, y1);

        printf("Enter the coordinates of the second card (x, y): ");
        int x2, y2;
        scanf("%d %d", &x2, &y2);

        flip_card(x2, y2);

        if (cards_match(board[x1][y1], board[x2][y2])) {
            board[x1][y1].is_matched = 1;
            board[x2][y2].is_matched = 1;
            score += 2;
            printf("Match!\n");
        } else {
            board[x1][y1].is_flipped = 0;
            board[x2][y2].is_flipped = 0;
            printf("No match.\n");
        }

        if (is_game_over()) {
            game_state = GAME_OVER;
        }
    }
}

// Define the main function
int main() {
    // Initialize the game board
    initialize_board();

    // Set the initial game state
    game_state = SETUP;

    // Start the game loop
    game_loop();

    // Print the final score
    printf("Final score: %d\n", score);

    return 0;
}