//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max (inclusive)
int rand_num(int min, int max) {
    return min + rand() % (max - min + 1);
}

// Function to generate a Bingo board with 25 random numbers
void generate_board(int board[25][25]) {
    srand(time(NULL));

    // Generate the first row
    for (int i = 0; i < 5; i++) {
        board[0][i] = rand_num(1, 25);
    }

    // Generate the remaining rows
    for (int i = 1; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            board[i][j] = rand_num(1, 25);
        }
    }
}

// Function to check if a Bingo board has a winning combination
int check_board(int board[25][25]) {
    for (int i = 0; i < 5; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][2] == board[i][3] && board[i][3] == board[i][4]) {
            return 1;
        }
    }
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[2][j] == board[3][j] && board[3][j] == board[4][j]) {
                return 1;
            }
        }
    }
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                if (board[i][j] == board[i][k] && board[i][k] == board[i][0] && board[i][0] == board[0][j]) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// Main function
int main() {
    int board[25][25];
    generate_board(board);

    printf("Bingo Board:\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    printf("Winning combination: ");
    if (check_board(board)) {
        printf("YES\n");
    } else {
        printf("NO\n");
    }

    return 0;
}