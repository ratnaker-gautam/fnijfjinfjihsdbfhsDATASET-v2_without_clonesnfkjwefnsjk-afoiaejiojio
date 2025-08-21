//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

void initialize_board(int board[BINGO_SIZE][BINGO_SIZE]) {
    int range_start[5] = {1, 16, 31, 46, 61};
    int range_end[5] = {15, 30, 45, 60, 75};
    
    for (int i = 0; i < BINGO_SIZE; i++) {
        bool chosen[MAX_NUMBER + 1] = {false};
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (i == 2 && j == 2) { // Free space in the center
                board[i][j] = 0;
                continue;
            }
            int num;
            do {
                num = rand() % (range_end[i] - range_start[i] + 1) + range_start[i];
            } while (chosen[num]);
            chosen[num] = true;
            board[i][j] = num;
        }
    }
}

void print_board(int board[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board[i][j] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", board[i][j]);
            }
        }
        printf("\n");
    }
}

bool check_bingo(int board[BINGO_SIZE][BINGO_SIZE]) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        int sum_row = 0, sum_col = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            sum_row += (board[i][j] == -1) ? 1 : 0; // Counting marked cells
            sum_col += (board[j][i] == -1) ? 1 : 0;
        }
        if (sum_row == BINGO_SIZE || sum_col == BINGO_SIZE) {
            return true;
        }
    }
    
    // Check diagonals
    int diag1 = 0, diag2 = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        diag1 += (board[i][i] == -1) ? 1 : 0;
        diag2 += (board[i][BINGO_SIZE - i - 1] == -1) ? 1 : 0;
    }
    return diag1 == BINGO_SIZE || diag2 == BINGO_SIZE;
}

void mark_number(int board[BINGO_SIZE][BINGO_SIZE], int num) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board[i][j] == num) {
                board[i][j] = -1; // Mark the number
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int board[BINGO_SIZE][BINGO_SIZE];
    initialize_board(board);
    
    printf("Welcome to the Mind-Bending Bingo Simulator!\n");
    print_board(board);
    
    int drawn_numbers[MAX_NUMBER + 1] = {0};
    int draw_count = 0;
    
    while (true) {
        if (draw_count >= MAX_NUMBER) {
            printf("All numbers have been drawn. Game over!\n");
            break;
        }
        
        int number;
        do {
            number = rand() % MAX_NUMBER + 1;
        } while (drawn_numbers[number]);
        drawn_numbers[number] = 1;
        draw_count++;
        
        printf("Drawn Number: %d\n", number);
        mark_number(board, number);
        print_board(board);
        
        if (check_bingo(board)) {
            printf("Bingo! You've won the game!\n");
            break;
        }
        
        printf("Press any key to draw the next number...\n");
        getchar(); // Wait for user input
    }
    
    return 0;
}