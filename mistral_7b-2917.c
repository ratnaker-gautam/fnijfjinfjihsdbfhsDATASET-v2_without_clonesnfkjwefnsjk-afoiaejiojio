//MISTRAL-7B DATASET v1.0 Category: Memory Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define MAX_TRIES 5

int main() {
    int target, num1, num2, array[ROWS][COLS], tries = 0;

    // Initialize array with random numbers
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            array[i][j] = rand() % 11 + 1;
        }
    }

    // Display array to the user
    printf("Find the pair that sums up to a given number:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%2d ", array[i][j]);
        }
        printf("\n");
    }

    // Ask user to find the pair
    do {
        printf("\nEnter the target number: ");
        scanf("%d", &target);

        tries++;
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                scanf("%d", &num1); // read first number
                if (num1 < 1 || num1 > ROWS * COLS) { // check if number is valid
                    printf("Invalid input. Please enter a number between 1 and %d.\n", ROWS * COLS);
                    i = -1; // go back to the beginning of the inner loop
                    break;
                }

                for (int k = 0; k < COLS; k++) {
                    if (j == k) continue; // skip diagonal elements
                    scanf("%d", &num2); // read second number
                    if (num2 < 1 || num2 > ROWS * COLS) { // check if number is valid
                        printf("Invalid input. Please enter a number between 1 and %d.\n", ROWS * COLS);
                        i = -1; // go back to the beginning of the inner loop
                        j = -1; // go back to the beginning of the current row
                        break;
                    }

                    if (num1 + num2 == target) { // check if sum equals target
                        printf("Congratulations! You found the pair (%d, %d).\n", num1, num2);
                        goto exit;
                    }
                }
            }
        }

        printf("Sorry, that's not the correct pair. Try again.\n");
    } while (tries <= MAX_TRIES);

    if (tries > MAX_TRIES) {
        printf("Sorry, you have used all your attempts. The pair is (%d, %d).\n", array[2][2], array[2][3]);
    }

exit:
    return 0;
}