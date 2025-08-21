//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: genious
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define MAX_SIZE 9
#define MAX_BOARD 9
#define MAX_NUM 9
#define MAX_ATTEMPTS 1000
#define MAX_STACK 1000

char board[MAX_BOARD][MAX_BOARD];
int num[MAX_BOARD][MAX_BOARD];
int attempts = 0;
int stack[MAX_STACK];
int top = -1;

void init_board() {
    int i, j;
    for (i = 0; i < MAX_BOARD; i++) {
        for (j = 0; j < MAX_BOARD; j++) {
            board[i][j] = '.';
            num[i][j] = 0;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < MAX_BOARD; i++) {
        for (j = 0; j < MAX_BOARD; j++) {
            printf("%d ", num[i][j]);
        }
        printf("\n");
    }
}

void push(int val) {
    if (top >= MAX_STACK - 1) {
        printf("Stack Overflow\n");
        exit(0);
    }
    top++;
    stack[top] = val;
}

int pop() {
    if (top <= -1) {
        printf("Stack Underflow\n");
        exit(0);
    }
    return stack[top--];
}

int is_valid(int x, int y) {
    int i, j;
    for (i = 0; i < MAX_BOARD; i++) {
        for (j = 0; j < MAX_BOARD; j++) {
            if (i == x && j == y)
                continue;
            if (board[i][j] == board[x][y]) {
                return 0;
            }
        }
    }
    return 1;
}

int is_complete() {
    int i, j;
    for (i = 0; i < MAX_BOARD; i++) {
        for (j = 0; j < MAX_BOARD; j++) {
            if (num[i][j] == 0)
                return 0;
        }
    }
    return 1;
}

int is_legal(int x, int y, int val) {
    int i, j;
    for (i = 0; i < MAX_BOARD; i++) {
        for (j = 0; j < MAX_BOARD; j++) {
            if (i == x && j == y)
                continue;
            if (board[i][j] == val) {
                return 0;
            }
        }
    }
    return 1;
}

void solve() {
    int x, y;
    while (!is_complete()) {
        x = rand() % MAX_BOARD;
        y = rand() % MAX_BOARD;
        while (!is_legal(x, y, num[x][y] + 1)) {
            num[x][y] = 0;
            x = rand() % MAX_BOARD;
            y = rand() % MAX_BOARD;
        }
        num[x][y]++;
        attempts++;
    }
    print_board();
}

int main() {
    srand(time(NULL));
    init_board();
    solve();
    return 0;
}