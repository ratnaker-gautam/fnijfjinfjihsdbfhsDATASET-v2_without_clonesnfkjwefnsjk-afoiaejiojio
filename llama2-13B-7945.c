//LLAMA2-13B DATASET v1.0 Category: Checkers Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_ROWS 8
#define BOARD_COLS 8
#define PIECE_SIZE 3
#define SURPRISE_MOVE 20

typedef struct {
    char type; // 'X' or 'O'
    int row;
    int col;
} Piece;

typedef struct {
    Piece player1[BOARD_ROWS][BOARD_COLS];
    Piece player2[BOARD_ROWS][BOARD_COLS];
    int player1Turn; // 0 for player 1, 1 for player 2
} Board;

void initBoard(Board *board) {
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            board->player1[i][j].type = ' '; // initialize as empty space
            board->player2[i][j].type = ' ';
        }
    }
    board->player1Turn = 0; // player 1 starts first
}

void printBoard(Board *board) {
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            if (board->player1[i][j].type == 'X') {
                printf("X");
            } else if (board->player1[i][j].type == 'O') {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void makeMove(Board *board, int row, int col) {
    if (board->player1Turn) {
        board->player1[row][col].type = board->player1Turn == 1 ? 'X' : 'O';
    } else {
        board->player2[row][col].type = board->player1Turn == 1 ? 'O' : 'X';
    }
    board->player1Turn = 1 - board->player1Turn; // switch players
}

void surpriseMove(Board *board) {
    int row, col;
    srand(time(NULL));
    row = rand() % BOARD_ROWS;
    col = rand() % BOARD_COLS;
    makeMove(board, row, col);
}

int checkWin(Board *board, char player) {
    for (int i = 0; i < BOARD_ROWS; i++) {
        if (board->player1[i][0].type == player && board->player1[i][BOARD_COLS - 1].type == player) {
            return 1; // vertical win
        }
        if (board->player1[0][i].type == player && board->player1[BOARD_ROWS - 1][i].type == player) {
            return 1; // horizontal win
        }
        if (board->player1[0][0].type == player && board->player1[BOARD_ROWS - 1][BOARD_COLS - 1].type == player) {
            return 1; // diagonal win
    }
    }
    return 0; // no win
}

int main() {
    Board board;
    initBoard(&board);
    char player1 = 'X'; // player 1 is X
    char player2 = 'O'; // player 2 is O

    while (1) {
        printBoard(&board);
        printf("Enter row and col to make a move (e.g. 1 2): ");
        int row, col;
        scanf("%d%d", &row, &col);
        makeMove(&board, row, col);

        if (checkWin(&board, player1)) {
            printf("Player %c wins!", player1);
            break;
        }

        if (rand() % 100 == SURPRISE_MOVE) {
            surpriseMove(&board);
        }
    }

    return 0;
}