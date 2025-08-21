//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Board representation */
enum Cell {
    EMPTY,
    X,
    O
};

struct Board {
    enum Cell cells[3][3];
};

/* Player representation */
enum Player {
    HUMAN,
    AI
};

/* Game state representation */
enum GameState {
    IN_PROGRESS,
    HUMAN_WIN,
    AI_WIN,
    DRAW
};

/* Function to print the board */
void print_board(const struct Board *board) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            switch (board->cells[i][j]) {
                case EMPTY:
                    printf(" ");
                    break;
                case X:
                    printf("X");
                    break;
                case O:
                    printf("O");
                    break;
            }
            if (j < 2) {
                printf("|");
            }
        }
        printf("\n");
        if (i < 2) {
            printf("---+---+---\n");
        }
    }
}

/* Function to check if a player has won */
enum GameState check_win(const struct Board *board, enum Player player) {
    enum Cell symbol = player == HUMAN ? X : O;

    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board->cells[i][0] == symbol &&
            board->cells[i][1] == symbol &&
            board->cells[i][2] == symbol) {
            return player == HUMAN ? HUMAN_WIN : AI_WIN;
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {
        if (board->cells[0][j] == symbol &&
            board->cells[1][j] == symbol &&
            board->cells[2][j] == symbol) {
            return player == HUMAN ? HUMAN_WIN : AI_WIN;
        }
    }

    // Check diagonals
    if (board->cells[0][0] == symbol &&
        board->cells[1][1] == symbol &&
        board->cells[2][2] == symbol) {
        return player == HUMAN ? HUMAN_WIN : AI_WIN;
    }
    if (board->cells[0][2] == symbol &&
        board->cells[1][1] == symbol &&
        board->cells[2][0] == symbol) {
        return player == HUMAN ? HUMAN_WIN : AI_WIN;
    }

    // Check for a draw
    int empty_cells = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board->cells[i][j] == EMPTY) {
                empty_cells++;
            }
        }
    }
    if (empty_cells == 0) {
        return DRAW;
    }

    // No winner or draw yet
    return IN_PROGRESS;
}

/* Function to get the best move for the AI */
int minimax(struct Board *board, enum Player player) {
    // Check if the game is over
    enum GameState state = check_win(board, player);
    if (state != IN_PROGRESS) {
        return state == HUMAN_WIN ? -1 : (state == AI_WIN ? 1 : 0);
    }

    // Initialize the best move and its score
    int best_score = -2;
    int best_move = -1;

    // Loop through all possible moves
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            // Check if the cell is empty
            if (board->cells[i][j] == EMPTY) {
                // Make the move
                board->cells[i][j] = player == HUMAN ? O : X;

                // Get the score for the move
                int score = -minimax(board, player == HUMAN ? AI : HUMAN);

                // Undo the move
                board->cells[i][j] = EMPTY;

                // Update the best move and score if necessary
                if (score > best_score) {
                    best_score = score;
                    best_move = i * 3 + j;
                }
            }
        }
    }

    // Return the best move
    return best_move;
}

/* Main game loop */
int main() {
    // Initialize the game board
    struct Board board;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board.cells[i][j] = EMPTY;
        }
    }

    // Initialize the game state
    enum GameState state = IN_PROGRESS;

    // Initialize the current player
    enum Player current_player = HUMAN;

    // Play the game until it is over
    while (state == IN_PROGRESS) {
        // Print the board
        print_board(&board);

        // Get the player's move
        int row, col;
        if (current_player == HUMAN) {
            printf("Enter your move (row, col): ");
            scanf("%d %d", &row, &col);
        } else {
            // Get the AI's move
            int move = minimax(&board, current_player);
            row = move / 3;
            col = move % 3;
        }

        // Make the move
        board.cells[row][col] = current_player == HUMAN ? X : O;

        // Check if the game is over
        state = check_win(&board, current_player);

        // Switch to the other player
        current_player = current_player == HUMAN ? AI : HUMAN;
    }

    // Print the final board
    print_board(&board);

    // Print the game result
    switch (state) {
        case HUMAN_WIN:
            printf("Human wins!\n");
            break;
        case AI_WIN:
            printf("AI wins!\n");
            break;
        case DRAW:
            printf("Draw!\n");
            break;
        default:
            printf("Error: Unknown game state.\n");
    }

    return 0;
}