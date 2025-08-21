//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4
#define MATCH_PAIRS 4

void shuffle(int arr[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int rand_row = rand() % ROWS;
            int rand_col = rand() % COLS;
            int temp = arr[i][j];
            arr[i][j] = arr[rand_row][rand_col];
            arr[rand_row][rand_col] = temp;
        }
    }
}

void print_board(int arr[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int arr[ROWS][COLS] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}};
    int player_score = 0;
    int matches = 0;
    int choice;
    int flag = 0;

    printf("Welcome to Memory Game!\n");
    printf("You have %d seconds to memorize the board.\n", 5);

    system("sleep 5");

    shuffle(arr);

    print_board(arr);

    while (matches < MATCH_PAIRS) {
        printf("\nEnter your choice (row col): ");
        scanf("%d %d", &choice, &choice);

        if (arr[choice][choice] == 0) {
            printf("Miss! Try again.\n");
        } else if (arr[choice][choice] == arr[choice][choice + 1]) {
            printf("Match! Keep going.\n");
            matches++;
        } else {
            printf("Miss! Try again.\n");
            flag = 1;
        }

        if (flag) {
            break;
        }
    }

    if (matches == MATCH_PAIRS) {
        printf("\nCongratulations! You won with a score of %d.\n", player_score);
    } else {
        printf("\nSorry, you lost with a score of %d.\n", player_score);
    }

    return 0;
}