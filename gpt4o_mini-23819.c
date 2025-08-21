//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_ROWS 5
#define BINGO_COLS 5
#define MAX_NUM 75

void initialize_board(int board[BINGO_ROWS][BINGO_COLS]) {
    int numbers[MAX_NUM] = {0};
    int count = 0;

    // Fill the bingo board with unique random numbers
    while (count < BINGO_ROWS * BINGO_COLS) {
        int num = (rand() % MAX_NUM) + 1;
        if (!numbers[num - 1]) {
            numbers[num - 1] = 1; // Mark as used
            board[count / BINGO_COLS][count % BINGO_COLS] = num;
            count++;
        }
    }

    // Set the free space
    board[2][2] = 0; // The center space is free
}

void print_board(int board[BINGO_ROWS][BINGO_COLS]) {
    printf("B   I   N   G   O\n");
    for (int r = 0; r < BINGO_ROWS; r++) {
        for (int c = 0; c < BINGO_COLS; c++) {
            if (board[r][c] == 0) {
                printf(" *  "); // Free space
            } else {
                printf("%-3d ", board[r][c]);
            }
        }
        printf("\n");
    }
}

bool check_bingo(int board[BINGO_ROWS][BINGO_COLS], int marked[BINGO_ROWS][BINGO_COLS]) {
    // Check rows
    for (int r = 0; r < BINGO_ROWS; r++) {
        bool row_complete = true;
        for (int c = 0; c < BINGO_COLS; c++) {
            if (!marked[r][c]) {
                row_complete = false;
                break;
            }
        }
        if (row_complete) {
            return true;
        }
    }

    // Check columns
    for (int c = 0; c < BINGO_COLS; c++) {
        bool col_complete = true;
        for (int r = 0; r < BINGO_ROWS; r++) {
            if (!marked[r][c]) {
                col_complete = false;
                break;
            }
        }
        if (col_complete) {
            return true;
        }
    }

    // Check diagonals
    bool diag1_complete = true;
    bool diag2_complete = true;
    for (int i = 0; i < BINGO_ROWS; i++) {
        if (!marked[i][i]) {
            diag1_complete = false;
        }
        if (!marked[i][BINGO_ROWS - 1 - i]) {
            diag2_complete = false;
        }
    }

    return diag1_complete || diag2_complete;
}

void mark_board(int board[BINGO_ROWS][BINGO_COLS], int marked[BINGO_ROWS][BINGO_COLS], int number) {
    for (int r = 0; r < BINGO_ROWS; r++) {
        for (int c = 0; c < BINGO_COLS; c++) {
            if (board[r][c] == number) {
                marked[r][c] = 1; // Mark this spot
                return;
            }
        }
    }
}

int main() {
    int bingo_board[BINGO_ROWS][BINGO_COLS];
    int marked[BINGO_ROWS][BINGO_COLS] = {0};
    int called_number;
    bool is_bingo = false;
    char command[10];

    srand(time(NULL)); // Seed the random number generator
    initialize_board(bingo_board);

    printf("Welcome to the SHOCKING BINGO Simulator! Are you ready for the exhilarating chaos ahead?\n");
    printf("Here’s your board:\n");
    print_board(bingo_board);

    while (!is_bingo) {
        printf("Type 'draw' to draw a number, or 'exit' to quit: ");
        scanf("%s", command);

        if (strcmp(command, "draw") == 0) {
            called_number = (rand() % MAX_NUM) + 1;
            printf("DREADFULLY SHOCKING! The number drawn is: %d\n", called_number);
            mark_board(bingo_board, marked, called_number);
            print_board(bingo_board);
            is_bingo = check_bingo(bingo_board, marked);

            if (is_bingo) {
                printf("BINGO! You’ve ACHIEVED the unthinkable victory! 🎉\n");
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Oh no! You’ve decided to flee from the BINGO madness!\n");
            break;
        } else {
            printf("What a mysterious command! Feel free to type 'draw' or 'exit'.\n");
        }
    }

    printf("Thank you for participating in this BINGO adventure. Until next time!\n");
    return 0;
}