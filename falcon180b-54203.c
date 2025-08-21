//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define ROW 20
#define COL 30

int board[ROW][COL];
int count = 0;
int percolate = 0;
int chance = 0;

void initBoard() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            board[i][j] = 0;
        }
    }
}

void printBoard() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (board[i][j] == 1) {
                printf("X ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

void checkPercolation() {
    int top = 0;
    int bottom = ROW - 1;
    while (top < bottom) {
        int randRow = rand() % (bottom - top + 1) + top;
        int randCol = rand() % COL;
        if (board[randRow][randCol] == 0) {
            board[randRow][randCol] = 1;
            count++;
        } else {
            count = 0;
        }
        top++;
        bottom--;
    }
    if (count == 5) {
        percolate = 1;
    }
}

void main() {
    srand(time(NULL));
    initBoard();
    int choice;
    while (1) {
        system("clear");
        printf("1. Percolate\n2. Print Board\n3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                checkPercolation();
                if (percolate == 1) {
                    printf("Percolation Occurred!\n");
                }
                break;
            case 2:
                printBoard();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
}