//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9
#define MAX_NUM 9

int board[MAX_SIZE][MAX_SIZE];
int solution[MAX_SIZE][MAX_SIZE];
int size;
int difficulty;

void initBoard() {
    int i, j;
    for(i = 0; i < size; i++) {
        for(j = 0; j < size; j++) {
            board[i][j] = 0;
        }
    }
}

void printBoard() {
    int i, j;
    for(i = 0; i < size; i++) {
        for(j = 0; j < size; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int isValid(int x, int y, int num) {
    int i, j;
    for(i = 0; i < size; i++) {
        if(board[i][y] == num || board[x][i] == num) {
            return 0;
        }
    }
    int startX = (x / 3) * 3;
    int startY = (y / 3) * 3;
    for(i = startX; i < startX + 3; i++) {
        for(j = startY; j < startY + 3; j++) {
            if(board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

void solve(int x, int y) {
    if(y == size) {
        y = 0;
        x++;
    }
    if(x == size) {
        printf("Solution found:\n");
        printBoard();
        exit(0);
    }
    if(board[x][y] == 0) {
        int num = 1;
        while(!isValid(x, y, num)) {
            num++;
        }
        board[x][y] = num;
        solve(x, y + 1);
    } else {
        solve(x, y + 1);
    }
}

int main(int argc, char *argv[]) {
    srand(time(NULL));
    size = MAX_SIZE;
    difficulty = rand() % 3 + 1;
    initBoard();
    for(int i = 0; i < size; i++) {
        for(int j = 0; j < size; j++) {
            board[i][j] = rand() % MAX_NUM + 1;
        }
    }
    solve(0, 0);
    return 0;
}