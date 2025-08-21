//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 4 // Size of the grid (4x4)
#define TOTAL_PAIRS (SIZE * SIZE) / 2

char symbols[TOTAL_PAIRS] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
char board[SIZE][SIZE];
int revealed[SIZE][SIZE] = {0}; // 0 means hidden, 1 means revealed

void shuffle_symbols();
void initialize_board();
void print_board();
int is_winner();
void ask_user(int *row, int *col);
void reveal_positions(int row1, int col1, int row2, int col2);
void game_loop(int attempts);

void shuffle_symbols() {
    srand(time(NULL));
    for (int i = 0; i < TOTAL_PAIRS; i++) {
        int r = rand() % TOTAL_PAIRS;
        char temp = symbols[i];
        symbols[i] = symbols[r];
        symbols[r] = temp;
    }
}

void initialize_board() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = ' ';
    
    int idx = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i * SIZE + j) < TOTAL_PAIRS * 2) {
                board[i][j] = symbols[idx / 2];
                if (idx % 2 == 1) idx++;
                else idx += 2; // Move to the next symbol
            }
        }
    }
}

void print_board() {
    printf("Current Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j])
                printf(" %c ", board[i][j]);
            else
                printf(" * ");
        }
        printf("\n");
    }
}

int is_winner() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (!revealed[i][j])
                return 0;
    return 1;
}

void ask_user(int *row, int *col) {
    printf("Enter row (0-3) and column (0-3): ");
    scanf("%d %d", row, col);
    if (*row < 0 || *row >= SIZE || *col < 0 || *col >= SIZE || revealed[*row][*col]) {
        printf("Invalid position! Try again.\n");
        ask_user(row, col);
    }
}

void reveal_positions(int row1, int col1, int row2, int col2) {
    revealed[row1][col1] = 1;
    revealed[row2][col2] = 1;
}

void game_loop(int attempts) {
    if (is_winner()) {
        printf("Congratulations! You've matched all pairs!\n");
        return;
    }
    
    int row1, col1, row2, col2;
    printf("\nAttempt %d:\n", attempts + 1);
    
    printf("Select first position:\n");
    ask_user(&row1, &col1);
    
    print_board();
    
    printf("Select second position:\n");
    ask_user(&row2, &col2);
    
    print_board();
    
    if (board[row1][col1] == board[row2][col2]) {
        printf("It's a match!\n");
        reveal_positions(row1, col1, row2, col2);
    } else {
        printf("Not a match! Try again.\n");
    }
    
    game_loop(attempts + 1);
}

int main() {
    shuffle_symbols();
    initialize_board();
    printf("Welcome to the Memory Game!\n");
    game_loop(0);
    return 0;
}