//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define M 10 // number of rows in the table
#define N 10 // number of columns in the table
#define MAX_GUESS 10 // maximum number of guesses allowed

// define the table values
int table[M][N] = {
    {1, 2, 3, 4, 5, 6, 7, 8, 9, 10},
    {11, 12, 13, 14, 15, 16, 17, 18, 19, 20},
    {21, 22, 23, 24, 25, 26, 27, 28, 29, 30},
    {31, 32, 33, 34, 35, 36, 37, 38, 39, 40},
    {41, 42, 43, 44, 45, 46, 47, 48, 49, 50}
};

// define the guess array
int guess[MAX_GUESS];

// define the current row and column indices
int row = 0;
int col = 0;

// define the current value
int value = 0;

// define the number of correct guesses
int correct = 0;

void init() {
    // initialize the guess array with random values
    for (int i = 0; i < MAX_GUESS; i++) {
        guess[i] = rand() % (M * N);
    }
}

void print_table() {
    printf("Table: \n");
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", table[i][j]);
        }
        printf("\n");
    }
}

void guess_loop() {
    // loop until the user makes a correct guess
    while (correct < M * N) {
        // prompt the user to make a guess
        printf("Guess a number between 1 and %d\n", M * N);
        scanf("%d", &guess[correct]);

        // check if the guess is correct
        if (guess[correct] >= 1 && guess[correct] <= M * N) {
            // find the row and column indices of the guess
            for (int i = 0; i < M; i++) {
                for (int j = 0; j < N; j++) {
                    if (guess[correct] == table[i][j]) {
                        row = i;
                        col = j;
                        break;
                    }
                }
                if (row != 0 && col != 0) {
                    break;
                }
            }

            // check if the guess is correct
            if (row == 0 || col == 0) {
                printf("Invalid guess. Try again.\n");
            } else {
                correct++;
                value = table[row][col];
                print_table();
            }
        } else {
            printf("Invalid guess. Try again.\n");
        }
    }
}

int main() {
    srand(time(NULL)); // initialize the random number generator
    init();
    guess_loop();
    return 0;
}