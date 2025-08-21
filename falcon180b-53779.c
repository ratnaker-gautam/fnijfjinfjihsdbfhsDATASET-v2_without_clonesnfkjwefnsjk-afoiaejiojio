//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define ROWS 4
#define COLS 4

void shuffle(int arr[][COLS], int n) {
    int i, j, temp;
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            temp = arr[i][j];
            arr[i][j] = arr[j][i];
            arr[j][i] = temp;
        }
    }
}

void print_board(int arr[][COLS], int n) {
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int board[ROWS][COLS];
    int i, j, n, count = 0;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 10;
        }
    }
    n = ROWS * COLS;
    printf("Original board:\n");
    print_board(board, n);
    shuffle(board, n);
    printf("\nShuffled board:\n");
    print_board(board, n);
    int flag = 0;
    while (flag == 0) {
        printf("\nEnter the coordinates of the first card: ");
        scanf("%d %d", &i, &j);
        if (board[i][j] == 0 || board[i][j] == -1) {
            printf("Invalid move! Try again.\n");
        } else if (board[i][j] == board[i][j + 1]) {
            count++;
            board[i][j] = -1;
            board[i][j + 1] = -1;
        } else {
            board[i][j] = 0;
            board[i][j + 1] = 0;
        }
        flag = 1;
        for (int k = 0; k < n; k++) {
            if (board[k / COLS][k % COLS]!= 0 && board[k / COLS][k % COLS]!= -1) {
                flag = 0;
                break;
            }
        }
        if (flag == 1) {
            printf("\nYou win!\n");
        }
    }
    return 0;
}