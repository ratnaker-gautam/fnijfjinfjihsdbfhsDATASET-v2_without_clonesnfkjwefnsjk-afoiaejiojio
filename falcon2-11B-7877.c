//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int bingo_numbers[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20};
    int num_numbers = sizeof(bingo_numbers)/sizeof(bingo_numbers[0]);
    int chosen_numbers[num_numbers];
    int i, j;
    int bingo = 0;
    int board[5][5] = {0};

    // Generate random bingo numbers
    for (i = 0; i < num_numbers; i++) {
        j = rand() % num_numbers;
        chosen_numbers[i] = bingo_numbers[j];
    }

    // Print the generated bingo numbers
    printf("Generated Bingo Numbers: ");
    for (i = 0; i < num_numbers; i++) {
        printf("%d ", chosen_numbers[i]);
    }
    printf("\n");

    // Display the bingo board
    printf("Bingo Board: \n");
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    // Play the game
    for (i = 0; i < num_numbers; i++) {
        for (j = 0; j < 5; j++) {
            if (bingo_numbers[i] == board[j][j]) {
                board[j][j] = 0;
                bingo = 1;
            }
        }
    }

    // Check if bingo
    if (bingo == 1) {
        printf("Bingo!\n");
    } else {
        printf("No Bingo\n");
    }

    return 0;
}