//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 75

int main() {
    int called_nums[MAX_NUM + 1];
    int card_nums[5][5];
    int i, j, num, row, col;

    srand(time(NULL));

    // Initialize called numbers array to 0
    for (i = 0; i <= MAX_NUM; i++) {
        called_nums[i] = 0;
    }

    // Initialize card numbers array
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            do {
                num = rand() % MAX_NUM + 1;
            } while (card_nums[i][j] == num);
            card_nums[i][j] = num;
        }
    }

    // Play game
    while (1) {
        // Call a random number
        do {
            num = rand() % MAX_NUM + 1;
        } while (called_nums[num]);
        called_nums[num] = 1;

        // Check for bingo
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                if (card_nums[i][j] == num) {
                    row = i;
                    col = j;
                    break;
                }
            }
        }

        // Print called number and updated card
        printf("Called number: %d\n", num);
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                if (i == row && j == col) {
                    printf("\x1b[32m%2d\x1b[0m ", card_nums[i][j]);
                } else {
                    printf("%2d ", card_nums[i][j]);
                }
            }
            putchar('\n');
        }

        // Check for winning card
        if (check_winning_card(card_nums, row, col)) {
            printf("Bingo!\n");
            break;
        }

        // Wait for user input to continue
        getchar();
    }

    return 0;
}

int check_winning_card(int card_nums[5][5], int row, int col) {
    int i, j;

    // Check row
    for (i = 0; i < 5; i++) {
        if (card_nums[row][i] != -1) {
            break;
        }
    }
    if (i == 5) {
        return 1;
    }

    // Check column
    for (j = 0; j < 5; j++) {
        if (card_nums[j][col] != -1) {
            break;
        }
    }
    if (j == 5) {
        return 1;
    }

    // Check diagonal
    if (row == col) {
        for (i = 0; i < 5; i++) {
            if (card_nums[i][i] != -1) {
                break;
            }
        }
        if (i == 5) {
            return 1;
        }
    }

    // Check anti-diagonal
    if (row + col == 4) {
        for (i = 0; i < 5; i++) {
            if (card_nums[i][4 - i] != -1) {
                break;
            }
        }
        if (i == 5) {
            return 1;
        }
    }

    return 0;
}