//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: puzzling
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

void simulateWeather(char board[ROWS][COLS]) {
    int sunny, cloudy, rainy;
    sunny = cloudy = rainy = 0;

    srand(time(0));

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == '.') {
                int randNum = rand() % 3;

                if (randNum == 0) {
                    board[i][j] = 'S';
                    sunny++;
                } else if (randNum == 1) {
                    board[i][j] = 'C';
                    cloudy++;
                } else {
                    board[i][j] = 'R';
                    rainy++;
                }
            }
        }
    }

    printf("Sunny: %d\nCloudy: %d\nRainy: %d\n", sunny, cloudy, rainy);
}

int main() {
    char board[ROWS][COLS];
    initBoard(board);
    printBoard(board);
    simulateWeather(board);
    return 0;
}