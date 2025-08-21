//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: peaceful
#include <stdio.h>

#define BOARD_SIZE  3
#define PLAYER_X    'X'
#define PLAYER_O    'O'
#define EMPTY_CELL  ' '

#define TRUE    1
#define FALSE   0

// Board representation
char board[BOARD_SIZE][BOARD_SIZE];

// Function prototypes
int is_valid_move(int x, int y);
int is_winning_move(int x, int y, char player);
int minimax(int depth, char player);
void print_board();

int main() {
    int x, y;

    // Initialize the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY_CELL;
        }
    }

    // Main game loop
    while (TRUE) {
        // Print the board
        print_board();

        // Get the player's move
        printf("Enter your move (x, y): ");
        scanf("%d %d", &x, &y);

        // Check if the move is valid
        if (!is_valid_move(x, y)) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        // Make the move
        board[x][y] = PLAYER_X;

        // Check if the player has won
        if (is_winning_move(x, y, PLAYER_X)) {
            printf("You win!\n");
            break;
        }

        // Get the AI's move
        int ai_move = minimax(0, PLAYER_O);

        // Make the AI's move
        board[ai_move / BOARD_SIZE][ai_move % BOARD_SIZE] = PLAYER_O;

        // Check if the AI has won
        if (is_winning_move(ai_move / BOARD_SIZE, ai_move % BOARD_SIZE, PLAYER_O)) {
            printf("AI wins!\n");
            break;
        }

        // Check if the game is a draw
        int draw = TRUE;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == EMPTY_CELL) {
                    draw = FALSE;
                    break;
                }
            }
        }

        if (draw) {
            printf("Game is a draw.\n");
            break;
        }
    }

    return 0;
}

// Check if the given move is valid
int is_valid_move(int x, int y) {
    return (x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE && board[x][y] == EMPTY_CELL);
}

// Check if the given move is a winning move for the given player
int is_winning_move(int x, int y, char player) {
    // Check the row
    int count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[x][i] == player) {
            count++;
        }
    }
    if (count == BOARD_SIZE) {
        return TRUE;
    }

    // Check the column
    count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][y] == player) {
            count++;
        }
    }
    if (count == BOARD_SIZE) {
        return TRUE;
    }

    // Check the main diagonal
    count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][i] == player) {
            count++;
        }
    }
    if (count == BOARD_SIZE) {
        return TRUE;
    }

    // Check the secondary diagonal
    count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][BOARD_SIZE - i - 1] == player) {
            count++;
        }
    }
    if (count == BOARD_SIZE) {
        return TRUE;
    }

    return FALSE;
}

// Minimax algorithm
int minimax(int depth, char player) {
    // Base case: the game is over
    if (is_winning_move(0, 0, PLAYER_X) || is_winning_move(0, 0, PLAYER_O) || !is_valid_move(0, 0)) {
        return 0;
    }

    // Recursively explore the possible moves and choose the best one
    int best_score = -1000;
    int best_move = -1;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (!is_valid_move(i, j)) {
                continue;
            }

            // Make the move
            board[i][j] = player;

            // Evaluate the move using minimax
            int score = minimax(depth + 1, (player == PLAYER_X) ? PLAYER_O : PLAYER_X);

            // Undo the move
            board[i][j] = EMPTY_CELL;

            // Update the best score and move if necessary
            if (score > best_score) {
                best_score = score;
                best_move = i * BOARD_SIZE + j;
            }
        }
    }

    return best_move;
}

// Print the board
void print_board() {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}