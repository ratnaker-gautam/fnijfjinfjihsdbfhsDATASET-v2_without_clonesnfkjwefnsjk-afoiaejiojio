//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int x;
    int y;
    int player;
} Piece;

typedef struct {
    Piece board[8][8];
} Board;

Board createBoard() {
    Board board;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board.board[i][j].player = -1;
        }
    }
    return board;
}

void printBoard(Board board) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%d ", board.board[i][j].player);
        }
        printf("\n");
    }
}

void movePiece(Board board, int x, int y, int player) {
    Piece temp;
    temp = board.board[x][y];
    board.board[x][y].player = -1;
    board.board[temp.x][temp.y].player = player;
    board.board[x][y] = temp;
}

int main() {
    Board board = createBoard();
    printBoard(board);
    
    while (1) {
        int x, y;
        printf("Player 1: Enter x and y coordinates (0-7): ");
        scanf("%d %d", &x, &y);
        if (x < 0 || x > 7 || y < 0 || y > 7 || board.board[x][y].player!= -1) {
            printf("Invalid move. Try again.\n");
            continue;
        }
        movePiece(board, x, y, 1);
        printBoard(board);
        
        if (checkForWin(board, 1)) {
            printf("Player 1 wins!\n");
            break;
        }
        
        printf("Player 2: Enter x and y coordinates (0-7): ");
        scanf("%d %d", &x, &y);
        if (x < 0 || x > 7 || y < 0 || y > 7 || board.board[x][y].player!= -1) {
            printf("Invalid move. Try again.\n");
            continue;
        }
        movePiece(board, x, y, 2);
        printBoard(board);
        
        if (checkForWin(board, 2)) {
            printf("Player 2 wins!\n");
            break;
        }
    }
    
    return 0;
}

int checkForWin(Board board, int player) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board.board[i][j].player == player && board.board[i][j].player!= -1) {
                for (int k = 0; k < 8; k++) {
                    if (board.board[i][k].player == player && board.board[i][k].player!= -1) {
                        for (int l = 0; l < 8; l++) {
                            if (board.board[k][l].player == player && board.board[k][l].player!= -1) {
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}