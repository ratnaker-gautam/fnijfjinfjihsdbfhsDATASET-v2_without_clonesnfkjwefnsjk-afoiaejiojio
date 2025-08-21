//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

void initialize_board(int board[BINGO_SIZE][BINGO_SIZE]) {
    int num = 1;
    
    for (int j = 0; j < BINGO_SIZE; j++) {
        int count = 0;
        while (count < BINGO_SIZE) {
            int random_num = rand() % MAX_NUMBER + 1;
            if (j == 0 && random_num <= 15) {
                board[count][j] = random_num;
                count++;
            } else if (j == 1 && random_num > 15 && random_num <= 30) {
                board[count][j] = random_num;
                count++;
            } else if (j == 2 && random_num > 30 && random_num <= 45) {
                board[count][j] = random_num;
                count++;
            } else if (j == 3 && random_num > 45 && random_num <= 60) {
                board[count][j] = random_num;
                count++;
            } else if (j == 4 && random_num > 60 && random_num <= 75) {
                board[count][j] = random_num;
                count++;
            }
        }
    }
    board[2][2] = 0; // Free space
    
    // Sorting each column of the board
    for (int j = 0; j < BINGO_SIZE; j++) {
        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int k = i + 1; k < BINGO_SIZE; k++) {
                if (board[i][j] > board[k][j]) {
                    int temp = board[i][j];
                    board[i][j] = board[k][j];
                    board[k][j] = temp;
                }
            }
        }
    }
}

void print_board(int board[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board[i][j] == 0)
                printf(" *  ");
            else
                printf("%2d  ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void mark_number(int board[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (board[i][j] == number) {
                board[i][j] = 0; // Mark the number (can use a different indicator)
            }
        }
    }
}

int check_bingo(int board[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns for Bingo
    for (int i = 0; i < BINGO_SIZE; i++) {
        int row_sum = 0;
        int col_sum = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            row_sum += board[i][j];
            col_sum += board[j][i];
        }
        if (row_sum == 0 || col_sum == 0) {
            return 1; // Bingo found
        }
    }

    // Check diagonals for Bingo
    int diag1_sum = 0, diag2_sum = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        diag1_sum += board[i][i];
        diag2_sum += board[i][BINGO_SIZE - 1 - i];
    }
    if (diag1_sum == 0 || diag2_sum == 0) {
        return 1; // Bingo found
    }

    return 0; // No Bingo
}

int main() {
    srand(time(NULL));  // Randomize seed
    int board[BINGO_SIZE][BINGO_SIZE];
    int called_numbers[MAX_NUMBER + 1] = {0}; // Track called numbers
    int winning = 0;

    initialize_board(board);
    printf("Your Bingo Board:\n");
    print_board(board);

    while (!winning) {
        int number;
        printf("Enter a called number (1-75) or 0 to exit: ");
        scanf("%d", &number);
        if (number == 0) {
            printf("Exiting the bingo game. Thanks for playing!\n");
            break;
        }
        if (number < 1 || number > 75 || called_numbers[number]) {
            printf("Invalid number! Try again.\n");
            continue;
        }
        called_numbers[number] = 1; // Mark number as called
        mark_number(board, number);
        printf("Number %d has been called and marked on your board.\n", number);
        print_board(board);
        winning = check_bingo(board);
    }

    if (winning) {
        printf("Congratulations, you got BINGO!\n");
    }

    return 0;
}