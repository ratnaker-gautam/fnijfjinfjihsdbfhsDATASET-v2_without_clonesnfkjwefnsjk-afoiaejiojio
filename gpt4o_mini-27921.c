//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY '.'

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char turn; // 'w' for White, 'b' for Black
} Game;

// Function to initialize the chessboard
void initialize_board(Game *game) {
    const char *initial_setup = 
        "rnbqkbnr" // Rank 8
        "pppppppp" // Rank 7
        "........" // Rank 6
        "........" // Rank 5
        "........" // Rank 4
        "........" // Rank 3
        "PPPPPPPP" // Rank 2
        "RNBQKBNR"; // Rank 1

    for (int i = 0; i < BOARD_SIZE; i++) {
        strncpy(game->board[i], initial_setup + (i * BOARD_SIZE), BOARD_SIZE);
        game->board[i][BOARD_SIZE] = '\0';
    }

    game->turn = 'w'; // White starts first
}

// Function to print the chessboard
void print_board(const Game *game) {
    printf("\n   A B C D E F G H\n");
    printf("  +----------------+\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%d | ", 8 - row);
        for (int col = 0; col < BOARD_SIZE; col++) {
            printf("%c ", game->board[row][col]);
        }
        printf("|\n");
    }
    printf("  +----------------+\n");
}

// Function to change turns
void change_turn(Game *game) {
    game->turn = (game->turn == 'w') ? 'b' : 'w';
}

// Function to make a move
int make_move(Game *game, const char *move) {
    int from_row = 8 - (move[1] - '0');
    int from_col = move[0] - 'A';
    int to_row = 8 - (move[3] - '0');
    int to_col = move[2] - 'A';

    // Check for basic validity
    if (from_row < 0 || from_row >= BOARD_SIZE || to_row < 0 || to_row >= BOARD_SIZE ||
        from_col < 0 || from_col >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
        printf("Oops! You cannot move there! Out of bounds!\n");
        return 0;
    }
    if (game->board[from_row][from_col] == EMPTY) {
        printf("Whoa there! You are trying to move an empty square! Silly goose!\n");
        return 0;
    }
    if ((game->turn == 'w' && game->board[from_row][from_col] >= 'a') ||
        (game->turn == 'b' && game->board[from_row][from_col] <= 'Z')) {
        printf("Uh-oh! You're trying to move the opponent's piece! That's not nice!\n");
        return 0;
    }
    // Move the piece
    game->board[to_row][to_col] = game->board[from_row][from_col];
    game->board[from_row][from_col] = EMPTY;

    printf("Move made: %s. It's now %c's turn!\n", move, game->turn);
    return 1;
}

// Main game loop
void play_game() {
    Game game;
    initialize_board(&game);

    while (1) {
        print_board(&game);
        char move[6]; // Moves will be in format "A2 A3"
        printf("Player %c, enter your move (e.g., A2 A3) or 'quit' to exit: ", game.turn);
        fgets(move, sizeof(move), stdin);
        move[strcspn(move, "\n")] = 0; // Remove trailing newline

        if (strcmp(move, "quit") == 0) {
            printf("And so, our courageous battle comes to an anticlimactic end! Bye!\n");
            break;
        }

        if (make_move(&game, move)) {
            change_turn(&game);
        }
    }
}

int main() {
    printf("Welcome to the Silly Chess Game!\n");
    printf("Prepare for mischief and some knightly shenanigans!!\n");
    play_game();
    return 0;
}