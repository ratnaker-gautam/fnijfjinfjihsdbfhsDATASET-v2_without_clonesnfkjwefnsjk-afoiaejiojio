//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define BINGO_NUMBERS 75

void initialize_board(int board[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[BINGO_NUMBERS] = {0};
    for (int i = 1; i <= BINGO_NUMBERS; i++) {
        numbers[i-1] = i;
    }
    
    // Shuffle the numbers array
    for (int i = BINGO_NUMBERS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }
    
    // Fill the bingo board
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            board[i][j] = numbers[i * BINGO_SIZE + j];
        }
    }
    
    // Set the center space to 0 (free space)
    board[BINGO_SIZE / 2][BINGO_SIZE / 2] = 0;
}

void print_board(int board[BINGO_SIZE][BINGO_SIZE]) {
    printf("B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board[i][j] == 0) 
                printf(" *  ");
            else
                printf("%-3d ", board[i][j]);
        }
        printf("\n");
    }
}

bool mark_number(int board[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board[i][j] == number) {
                board[i][j] = 0; // Mark the number as called
                return true;
            }
        }
    }
    return false;
}

bool check_bingo(int board[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns for bingo
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((board[i][0] == 0 && board[i][1] == 0 && board[i][2] == 0 && 
             board[i][3] == 0 && board[i][4] == 0) ||
            (board[0][i] == 0 && board[1][i] == 0 && board[2][i] == 0 && 
             board[3][i] == 0 && board[4][i] == 0)) {
            return true;
        }
    }

    // Check diagonals for bingo
    if ((board[0][0] == 0 && board[1][1] == 0 && board[2][2] == 0 && 
         board[3][3] == 0 && board[4][4] == 0) ||
        (board[0][4] == 0 && board[1][3] == 0 && board[2][2] == 0 && 
         board[3][1] == 0 && board[4][0] == 0)) {
        return true;
    }

    return false;
}

int main() {
    int board[BINGO_SIZE][BINGO_SIZE];
    
    srand(time(NULL)); // Seed for random number generation
    initialize_board(board);
    
    printf("Your Bingo Board:\n");
    print_board(board);
    
    int called_number, bingo_flag = 0;
    printf("Press Enter to call a number, or type '-1' to quit.\n");

    while (1) {
        printf("Enter called number (1-75): ");
        scanf("%d", &called_number);
        
        if (called_number == -1) {
            printf("Exiting the game!\n");
            break;
        }

        if (called_number < 1 || called_number > 75) {
            printf("Invalid number! Please enter a number between 1 and 75.\n");
            continue;
        }

        if (mark_number(board, called_number)) {
            printf("Marked number: %d\n", called_number);
        } else {
            printf("Number %d was not on the board.\n", called_number);
        }
        
        print_board(board);
        
        if (check_bingo(board)) {
            printf("Bingo! You've won!\n");
            bingo_flag = 1;
            break;
        }
    }

    if (!bingo_flag) {
        printf("Thanks for playing! No bingo this time.\n");
    }
    
    return 0;
}