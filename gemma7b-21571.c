//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: artistic
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#define BOARD_SIZE 3

typedef struct Cell {
    int x, y;
    char state;
} Cell;

Cell cells[BOARD_SIZE][BOARD_SIZE];

void initializeBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            cells[i][j].x = i;
            cells[i][j].y = j;
            cells[i][j].state = 'N';
        }
    }
}

void drawBoard() {
    printf("   |---|---|---|\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (cells[i][j].state) {
                case 'X':
                    printf(" | X |");
                    break;
                case 'O':
                    printf(" | O |");
                    break;
                default:
                    printf(" |   |");
            }
            if (j < BOARD_SIZE - 1) {
                printf("|");
            } else {
                printf("|\n");
            }
        }
    }
    printf("   |---|---|---|\n");
}

void placePiece(int x, int y, char piece) {
    if (cells[x][y].state == 'N') {
        cells[x][y].state = piece;
    }
}

int checkWin(char piece) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (cells[0][i].state == piece && cells[1][i].state == piece && cells[2][i].state == piece) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (cells[j][0].state == piece && cells[j][1].state == piece && cells[j][2].state == piece) {
            return 1;
        }
    }

    // Check diagonals
    if (cells[0][0].state == piece && cells[1][1].state == piece && cells[2][2].state == piece) {
        return 1;
    }
    if (cells[0][2].state == piece && cells[1][1].state == piece && cells[2][0].state == piece) {
        return 1;
    }

    return 0;
}

int main() {
    initializeBoard();
    drawBoard();

    char current_player = 'X';

    while (!checkWin(current_player) && cells[2][2].state != 'N') {
        int x, y;
        printf("Enter your move (x, y): ");
        scanf("%d %d", &x, &y);

        placePiece(x, y, current_player);

        drawBoard();

        current_player = (current_player == 'X') ? 'O' : 'X';
    }

    drawBoard();

    if (checkWin(current_player)) {
        printf("You won!");
    } else {
        printf("It's a draw!");
    }

    return 0;
}