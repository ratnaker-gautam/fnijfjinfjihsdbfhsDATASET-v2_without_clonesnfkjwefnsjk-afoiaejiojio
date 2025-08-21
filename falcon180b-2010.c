//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: distributed
#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>

#define MAX 9

int board[MAX][MAX];
int count = 0;
int row[MAX];
int col[MAX];
int box[MAX];
int value;

void initializearray();
void printarray();
void checkwin();
void *sudoku(void *param);

int main(int argc, char *argv[]) {
    initializearray();
    int i, j;
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            board[i][j] = 0;
        }
    }
    int numthreads = 4;
    pthread_t threads[numthreads];
    int rowsperthread = MAX / numthreads;
    int startrow;
    for (i = 0; i < numthreads; i++) {
        startrow = i * rowsperthread;
        pthread_create(&threads[i], NULL, sudoku, (void *) startrow);
    }
    for (i = 0; i < numthreads; i++) {
        pthread_join(threads[i], NULL);
    }
    checkwin();
    return 0;
}

void initializearray() {
    int i, j;
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            board[i][j] = 0;
        }
    }
}

void printarray() {
    int i, j;
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void checkwin() {
    int i, j;
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            if (board[i][j] == 0) {
                return;
            }
        }
    }
    printf("Congratulations! You have won!\n");
    exit(0);
}

void *sudoku(void *param) {
    int startrow = *((int *) param);
    int i, j;
    for (i = startrow; i < startrow + MAX / 4; i++) {
        for (j = 0; j < MAX; j++) {
            if (board[i][j] == 0) {
                board[i][j] = value;
                if (checkrow(i, j) && checkcol(j) && checkbox(i, j)) {
                    count++;
                } else {
                    board[i][j] = 0;
                }
            }
        }
    }
    pthread_exit(0);
}

int checkrow(int row, int col) {
    int i;
    for (i = 0; i < MAX; i++) {
        if (board[row][i] == board[row][col]) {
            return 0;
        }
    }
    return 1;
}

int checkcol(int col) {
    int i;
    for (i = 0; i < MAX; i++) {
        if (board[0][col] == board[i][col]) {
            return 0;
        }
    }
    return 1;
}

int checkbox(int row, int col) {
    int i, j;
    for (i = row - row % 3; i < row; i++) {
        for (j = col - col % 3; j < col; j++) {
            if (board[i][j] == board[row][col]) {
                return 0;
            }
        }
    }
    return 1;
}