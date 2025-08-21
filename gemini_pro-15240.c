//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

// Board size
#define SIZE 3

// Player symbols
#define X 'X'
#define O 'O'
#define EMPTY ' '

// Game state
enum State {
    PLAYING,
    X_WIN,
    O_WIN,
    TIE
};

// Function prototypes
void print_board(char board[SIZE][SIZE]);
int check_win(char board[SIZE][SIZE]);
int get_best_move(char board[SIZE][SIZE], char symbol);
int minimax(char board[SIZE][SIZE], char symbol, int depth);

int main() {
    // Initialize the game board
    char board[SIZE][SIZE] = {
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY},
        {EMPTY, EMPTY, EMPTY}
    };

    // Game state
    enum State state = PLAYING;

    // Player turn
    char turn = X;

    // Main game loop
    while (state == PLAYING) {
        // Print the game board
        print_board(board);

        // Get the player's move
        int row, col;
        if (turn == X) {
            printf("Human (X), enter your move (row, col): ");
            scanf("%d %d", &row, &col);
        } else {
            // Get the AI's move
            int best_move = get_best_move(board, turn);
            row = best_move / SIZE;
            col = best_move % SIZE;
        }

        // Check if the move is valid
        if (board[row][col] != EMPTY) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        // Place the player's symbol on the board
        board[row][col] = turn;

        // Check if the game is over
        state = check_win(board);

        // Change the turn
        turn = (turn == X) ? O : X;
    }

    // Print the final game board
    print_board(board);

    // Print the game result
    switch (state) {
        case X_WIN:
            printf("Human (X) wins!\n");
            break;
        case O_WIN:
            printf("AI (O) wins!\n");
            break;
        case TIE:
            printf("Tie!\n");
            break;
    }

    return 0;
}

void print_board(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int check_win(char board[SIZE][SIZE]) {
    // Check rows
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] != EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return (board[i][0] == X) ? X_WIN : O_WIN;
        }
    }

    // Check columns
    for (int j = 0; j < SIZE; j++) {
        if (board[0][j] != EMPTY && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            return (board[0][j] == X) ? X_WIN : O_WIN;
        }
    }

    // Check diagonals
    if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return (board[0][0] == X) ? X_WIN : O_WIN;
    }
    if (board[0][2] != EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return (board[0][2] == X) ? X_WIN : O_WIN;
    }

    // Check for a tie
    int empty_cells = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                empty_cells++;
            }
        }
    }
    if (empty_cells == 0) {
        return TIE;
    }

    // The game is still playing
    return PLAYING;
}

int get_best_move(char board[SIZE][SIZE], char symbol) {
    int best_score = -1000;
    int best_move = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            // Check if the cell is empty
            if (board[i][j] == EMPTY) {
                // Make the move
                board[i][j] = symbol;

                // Get the score for the move
                int score = minimax(board, (symbol == X) ? O : X, 0);

                // Undo the move
                board[i][j] = EMPTY;

                // Update the best score and move if necessary
                if (score > best_score) {
                    best_score = score;
                    best_move = i * SIZE + j;
                }
            }
        }
    }

    return best_move;
}

int minimax(char board[SIZE][SIZE], char symbol, int depth) {
    // Check if the game is over
    int state = check_win(board);
    if (state != PLAYING) {
        return (state == X_WIN) ? -10 : 10;
    }

    // Maximize or minimize the score
    int score = (symbol == X) ? -1000 : 1000;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            // Check if the cell is empty
            if (board[i][j] == EMPTY) {
                // Make the move
                board[i][j] = symbol;

                // Get the score for the move
                int new_score = minimax(board, (symbol == X) ? O : X, depth + 1);

                // Undo the move
                board[i][j] = EMPTY;

                // Update the score
                if ((symbol == X && new_score > score) || (symbol == O && new_score < score)) {
                    score = new_score;
                }
            }
        }
    }

    return score;
}