//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Game constants
#define NUM_PAIRS 8
#define BOARD_SIZE 4
#define MAX_TURNS 10

// Card states
#define CARD_HIDDEN 0
#define CARD_SHOWN 1
#define CARD_MATCHED 2

// Card types
typedef enum {
    TYPE_A,
    TYPE_B,
    TYPE_C,
    TYPE_D,
    TYPE_E,
    TYPE_F,
    TYPE_G,
    TYPE_H
} CardType;

// Card struct
typedef struct {
    CardType type;
    int state;
} Card;

// Game state
typedef struct {
    Card board[BOARD_SIZE][BOARD_SIZE];
    int turns_remaining;
    int pairs_matched;
} GameState;

// Function prototypes
void init_game(GameState *game);
void print_board(GameState *game);
int get_player_input(GameState *game);
int check_match(GameState *game, int row1, int col1, int row2, int col2);
int game_over(GameState *game);

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a new game state
    GameState game;

    // Initialize the game
    init_game(&game);

    // Print the initial game board
    print_board(&game);

    // Get player input
    while (!game_over(&game)) {
        int row1, col1, row2, col2;
        printf("Enter the coordinates of two cards to flip (e.g. 1 2 3 4): ");
        scanf("%d %d %d %d", &row1, &col1, &row2, &col2);

        // Check if the input is valid
        if (row1 < 1 || row1 > BOARD_SIZE || col1 < 1 || col1 > BOARD_SIZE ||
            row2 < 1 || row2 > BOARD_SIZE || col2 < 1 || col2 > BOARD_SIZE) {
            printf("Invalid input. Please enter valid coordinates.\n");
            continue;
        }

        // Flip the cards
        game.board[row1 - 1][col1 - 1].state = CARD_SHOWN;
        game.board[row2 - 1][col2 - 1].state = CARD_SHOWN;

        // Print the updated game board
        print_board(&game);

        // Check if the cards match
        if (check_match(&game, row1 - 1, col1 - 1, row2 - 1, col2 - 1)) {
            printf("Match!\n");

            // Increment the number of pairs matched
            game.pairs_matched++;
        } else {
            printf("No match.\n");

            // Hide the cards
            game.board[row1 - 1][col1 - 1].state = CARD_HIDDEN;
            game.board[row2 - 1][col2 - 1].state = CARD_HIDDEN;
        }

        // Decrement the number of turns remaining
        game.turns_remaining--;
    }

    // Print the final game board
    print_board(&game);

    // Check if the player won or lost
    if (game.pairs_matched == NUM_PAIRS) {
        printf("Congratulations! You won the game!\n");
    } else {
        printf("Sorry, you lost the game.\n");
    }

    return 0;
}

void init_game(GameState *game) {
    // Create a deck of cards
    Card deck[NUM_PAIRS * 2];
    for (int i = 0; i < NUM_PAIRS; i++) {
        deck[i * 2].type = i;
        deck[i * 2].state = CARD_HIDDEN;
        deck[i * 2 + 1].type = i;
        deck[i * 2 + 1].state = CARD_HIDDEN;
    }

    // Shuffle the deck
    for (int i = 0; i < NUM_PAIRS * 2; i++) {
        int r = rand() % (NUM_PAIRS * 2);
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }

    // Deal the cards to the board
    int index = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j] = deck[index++];
        }
    }

    // Set the initial number of turns remaining
    game->turns_remaining = MAX_TURNS;

    // Set the initial number of pairs matched
    game->pairs_matched = 0;
}

void print_board(GameState *game) {
    // Print the top border
    printf("    ");
    for (int i = 1; i <= BOARD_SIZE; i++) {
        printf("%2d ", i);
    }
    printf("\n");

    // Print the rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            Card card = game->board[i][j];
            if (card.state == CARD_HIDDEN) {
                printf("## ");
            } else if (card.state == CARD_SHOWN) {
                switch (card.type) {
                    case TYPE_A: printf("A  "); break;
                    case TYPE_B: printf("B  "); break;
                    case TYPE_C: printf("C  "); break;
                    case TYPE_D: printf("D  "); break;
                    case TYPE_E: printf("E  "); break;
                    case TYPE_F: printf("F  "); break;
                    case TYPE_G: printf("G  "); break;
                    case TYPE_H: printf("H  "); break;
                }
            } else if (card.state == CARD_MATCHED) {
                printf("** ");
            }
        }
        printf("\n");
    }

    // Print the bottom border
    printf("    ");
    for (int i = 1; i <= BOARD_SIZE; i++) {
        printf("---");
    }
    printf("\n");
}

int get_player_input(GameState *game) {
    int row1, col1, row2, col2;
    printf("Enter the coordinates of two cards to flip (e.g. 1 2 3 4): ");
    scanf("%d %d %d %d", &row1, &col1, &row2, &col2);

    // Check if the input is valid
    if (row1 < 1 || row1 > BOARD_SIZE || col1 < 1 || col1 > BOARD_SIZE ||
        row2 < 1 || row2 > BOARD_SIZE || col2 < 1 || col2 > BOARD_SIZE) {
        printf("Invalid input. Please enter valid coordinates.\n");
        return -1;
    }

    // Check if the cards are already shown
    if (game->board[row1 - 1][col1 - 1].state == CARD_SHOWN ||
        game->board[row2 - 1][col2 - 1].state == CARD_SHOWN) {
        printf("One or both of the cards are already shown. Please enter valid coordinates.\n");
        return -1;
    }

    return 0;
}

int check_match(GameState *game, int row1, int col1, int row2, int col2) {
    // Check if the cards match
    if (game->board[row1][col1].type == game->board[row2][col2].type) {
        // Mark the cards as matched
        game->board[row1][col1].state = CARD_MATCHED;
        game->board[row2][col2].state = CARD_MATCHED;
        return 1;
    } else {
        return 0;
    }
}

int game_over(GameState *game) {
    // Check if the player has won
    if (game->pairs_matched == NUM_PAIRS) {
        return 1;
    }

    // Check if the player has run out of turns
    if (game->turns_remaining == 0) {
        return 1;
    }

    // The game is not over yet
    return 0;
}