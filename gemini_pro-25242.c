//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

// GameState represents the state of the game
typedef enum {
    PLAYING,
    X_WON,
    O_WON,
    DRAW
} GameState;

// Player represents the player who is making the move
typedef enum {
    X,
    O
} Player;

// Board represents the state of the game board
typedef struct {
    char cells[BOARD_SIZE][BOARD_SIZE];
} Board;

// createBoard creates a new game board
Board createBoard() {
    Board board;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board.cells[i][j] = ' ';
        }
    }
    return board;
}

// printBoard prints the game board to the console
void printBoard(Board board) {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board.cells[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// getValidMoves returns a list of all valid moves for the given player
char** getValidMoves(Board board, Player player) {
    char** moves = malloc(BOARD_SIZE * BOARD_SIZE * sizeof(char*));
    int numMoves = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board.cells[i][j] == ' ') {
                char* move = malloc(3 * sizeof(char));
                sprintf(move, "%d %d", i, j);
                moves[numMoves++] = move;
            }
        }
    }
    return moves;
}

// makeMove makes the specified move on the game board
void makeMove(Board* board, Player player, char* move) {
    int row, col;
    sscanf(move, "%d %d", &row, &col);
    board->cells[row][col] = (player == X) ? 'X' : 'O';
}

// evaluateBoard evaluates the game board and returns the current GameState
GameState evaluateBoard(Board board) {
    // Check for a win in rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board.cells[i][0] == board.cells[i][1] && board.cells[i][1] == board.cells[i][2] && board.cells[i][0] != ' ') {
            return (board.cells[i][0] == 'X') ? X_WON : O_WON;
        }
    }

    // Check for a win in columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board.cells[0][j] == board.cells[1][j] && board.cells[1][j] == board.cells[2][j] && board.cells[0][j] != ' ') {
            return (board.cells[0][j] == 'X') ? X_WON : O_WON;
        }
    }

    // Check for a win in diagonals
    if (board.cells[0][0] == board.cells[1][1] && board.cells[1][1] == board.cells[2][2] && board.cells[0][0] != ' ') {
        return (board.cells[0][0] == 'X') ? X_WON : O_WON;
    }
    if (board.cells[0][2] == board.cells[1][1] && board.cells[1][1] == board.cells[2][0] && board.cells[0][2] != ' ') {
        return (board.cells[0][2] == 'X') ? X_WON : O_WON;
    }

    // Check for a draw
    int numEmptyCells = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board.cells[i][j] == ' ') {
                numEmptyCells++;
            }
        }
    }
    if (numEmptyCells == 0) {
        return DRAW;
    }

    // Otherwise, the game is still being played
    return PLAYING;
}

// minimax algorithm for finding the best move for the AI
char* minimax(Board board, Player player, int depth) {
    // Get all valid moves for the current player
    char** moves = getValidMoves(board, player);
    int numMoves = 0;
    while (moves[numMoves] != NULL) {
        numMoves++;
    }

    // If there are no valid moves, then the game is over
    if (numMoves == 0) {
        return NULL;
    }

    // Evaluate the current board state
    GameState gameState = evaluateBoard(board);
    if (gameState != PLAYING) {
        return NULL;
    }

    // Create an array to store the scores for each move
    int scores[numMoves];

    // Calculate the score for each move
    for (int i = 0; i < numMoves; i++) {
        // Make the move on the board
        makeMove(&board, player, moves[i]);

        // Evaluate the new board state
        GameState newGameState = evaluateBoard(board);

        // Undo the move
        board.cells[atoi(strtok(moves[i], " "))][atoi(strtok(NULL, " "))] = ' ';

        // Get the score for the move
        if (newGameState == X_WON) {
            scores[i] = 10;
        } else if (newGameState == O_WON) {
            scores[i] = -10;
        } else if (newGameState == DRAW) {
            scores[i] = 0;
        } else {
            // Recursively call minimax for the other player
            char* bestMove = minimax(board, (player == X) ? O : X, depth + 1);
            if (bestMove == NULL) {
                scores[i] = 0;
            } else {
                scores[i] = -scores[atoi(bestMove)];
            }
        }
    }

    // Find the move with the highest score
    int bestScore = -1000;
    int bestMoveIndex = -1;
    for (int i = 0; i < numMoves; i++) {
        if (scores[i] > bestScore) {
            bestScore = scores[i];
            bestMoveIndex = i;
        }
    }

    // Return the best move
    return moves[bestMoveIndex];
}

// playGame plays a game of Tic Tac Toe between the AI and a human player
void playGame() {
    // Create a new game board
    Board board = createBoard();

    // Set the current player to X
    Player player = X;

    // Loop until the game is over
    while (evaluateBoard(board) == PLAYING) {
        // Print the game board
        printBoard(board);

        // Get the player's move
        char* move = NULL;
        if (player == X) {
            // Get the AI's move
            move = minimax(board, player, 0);
        } else {
            // Get the human player's move
            printf("Enter your move (row col): ");
            move = malloc(3 * sizeof(char));
            scanf("%s", move);
        }

        // Make the move on the board
        makeMove(&board, player, move);

        // Switch to the other player
        player = (player == X) ? O : X;
    }

    // Print the final game board
    printBoard(board);

    // Print the winner
    GameState gameState = evaluateBoard(board);
    if (gameState == X_WON) {
        printf("X wins!\n");
    } else if (gameState == O_WON) {
        printf("O wins!\n");
    } else {
        printf("Draw!\n");
    }
}

// main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Play the game
    playGame();

    return 0;
}