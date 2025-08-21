//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define NUM_BALLS 75

void print_ball(int ball) {
    if (ball < 10) {
        printf("B%d ", ball);
    } else if (ball < 100) {
        printf("B%d ", ball);
    } else {
        printf("B%d ", ball);
    }
}

void print_card(int card[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("B%d ", card[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    int card[MAX_ROWS][MAX_COLS] = {{0}}; // Initialize with zeros
    int num_rows = 0, num_cols = 0;

    for (int i = 0; i < NUM_BALLS; i++) {
        int row = rand() % MAX_ROWS;
        int col = rand() % MAX_COLS;

        if (card[row][col] == 0) {
            card[row][col] = i + 1;
            num_rows++;
        }
    }

    printf("Your bingo card:\n");
    print_card(card);

    int user_input;
    int flag = 0;

    while (flag == 0) {
        printf("Enter a number: ");
        scanf("%d", &user_input);

        int row = 0, col = 0;

        for (int i = 0; i < MAX_ROWS; i++) {
            for (int j = 0; j < MAX_COLS; j++) {
                if (card[i][j] == user_input) {
                    row = i;
                    col = j;
                }
            }
        }

        if (row == 0 && col == 0) {
            printf("Invalid input.\n");
        } else {
            card[row][col] = 0;
            num_rows--;
            num_cols--;

            if (num_rows == 0) {
                printf("Congratulations! You won!\n");
                flag = 1;
            }
        }
    }

    return 0;
}