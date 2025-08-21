//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

void initBoard(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = '.';
        }
    }
}

void printBoard(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

void generateMaze(char board[ROWS][COLS]) {
    int startX = rand() % ROWS;
    int startY = rand() % COLS;
    board[startX][startY] = 'S';
    board[startX][startY+1] = '.';
    board[startX][startY-1] = '.';
    board[startX+1][startY] = '.';
    board[startX-1][startY] = '.';
}

int main() {
    srand(time(NULL));
    char board[ROWS][COLS];
    initBoard(board);
    generateMaze(board);
    int playerX = 0;
    int playerY = 0;
    while (1) {
        system("clear");
        printBoard(board);
        if (board[playerX][playerY] == 'S') {
            printf("You win!");
            break;
        }
        char input;
        scanf("%c", &input);
        if (input == 'w' && board[playerX][playerY-1] == '.') {
            playerY--;
        } else if (input =='s' && board[playerX][playerY+1] == '.') {
            playerY++;
        } else if (input == 'a' && board[playerX-1][playerY] == '.') {
            playerX--;
        } else if (input == 'd' && board[playerX+1][playerY] == '.') {
            playerX++;
        }
        if (board[playerX][playerY]!= '.') {
            printf("You lose!");
            break;
        }
    }
    return 0;
}