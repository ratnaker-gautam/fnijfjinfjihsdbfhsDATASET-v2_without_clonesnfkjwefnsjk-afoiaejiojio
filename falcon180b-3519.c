//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define MAX_ATTEMPTS 5

int board[SIZE][SIZE];
int attempts_left;
int selected_row, selected_col;

void init_board() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            board[i][j] = -1;
        }
    }
}

void generate_board() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j] == 0) {
                printf("_");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

int check_match(int row, int col) {
    if(board[row][col] == 0) {
        return 0;
    }
    if(board[row][col]!= board[selected_row][selected_col]) {
        return 0;
    }
    return 1;
}

void check_win() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j] == 0) {
                return;
            }
        }
    }
    printf("Congratulations! You win!\n");
    exit(0);
}

void select_tile(int row, int col) {
    if(attempts_left == 0) {
        printf("Game over. You lose.\n");
        exit(0);
    }
    if(board[row][col] == 0) {
        return;
    }
    if(board[row][col] == board[selected_row][selected_col]) {
        board[row][col] = -1;
        board[selected_row][selected_col] = -1;
        selected_row = row;
        selected_col = col;
        attempts_left += 2;
        check_win();
    } else {
        attempts_left--;
        board[row][col] = -1;
        selected_row = row;
        selected_col = col;
    }
}

int main() {
    srand(time(NULL));
    init_board();
    generate_board();
    print_board();
    attempts_left = MAX_ATTEMPTS;
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j] == 0) {
                selected_row = i;
                selected_col = j;
            }
        }
    }
    while(attempts_left > 0) {
        print_board();
        int input;
        scanf("%d", &input);
        if(input < 1 || input > SIZE) {
            printf("Invalid input. Try again.\n");
            continue;
        }
        select_tile(input - 1, 0);
        if(attempts_left > 0) {
            printf("Select another tile:\n");
        }
    }
    return 0;
}