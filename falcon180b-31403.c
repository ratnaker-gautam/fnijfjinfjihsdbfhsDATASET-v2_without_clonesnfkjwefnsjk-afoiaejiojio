//Falcon-180B DATASET v1.0 Category: Table Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define NUM_ROWS 15
#define NUM_COLS 20

void drawBoard(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

void generateBoard(char board[HEIGHT][WIDTH]) {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2? 'X' : 'O';
        }
    }
}

void printInstructions() {
    printf("Welcome to the C Table Game!\n");
    printf("The objective of the game is to find the hidden treasure.\n");
    printf("The treasure is located at a random position on the board.\n");
    printf("Use the arrow keys to move around the board.\n");
    printf("Press 'q' to quit the game.\n");
}

int main() {
    system("clear");
    char board[HEIGHT][WIDTH];
    generateBoard(board);

    int playerRow = 0;
    int playerCol = 0;

    while (1) {
        system("clear");
        printInstructions();
        drawBoard(board);
        printf("You are currently at row %d, column %d.\n", playerRow, playerCol);

        char input = getchar();

        switch (input) {
            case 'w':
                if (playerRow > 0 && board[playerRow - 1][playerCol]!= '#') {
                    playerRow--;
                }
                break;
            case's':
                if (playerRow < HEIGHT - 1 && board[playerRow + 1][playerCol]!= '#') {
                    playerRow++;
                }
                break;
            case 'a':
                if (playerCol > 0 && board[playerRow][playerCol - 1]!= '#') {
                    playerCol--;
                }
                break;
            case 'd':
                if (playerCol < WIDTH - 1 && board[playerRow][playerCol + 1]!= '#') {
                    playerCol++;
                }
                break;
            case 'q':
                return 0;
            default:
                break;
        }

        if (board[playerRow][playerCol] == 'T') {
            printf("Congratulations! You found the treasure!\n");
            return 0;
        }
    }

    return 0;
}