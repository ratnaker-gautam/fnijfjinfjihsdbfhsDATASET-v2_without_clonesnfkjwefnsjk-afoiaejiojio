//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int n, i, j, k, count = 0;
    int bingo[5][5] = {{0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}};
    int called_numbers[75];
    char input[2];
    srand(time(NULL));

    // Fill the bingo array with random numbers
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            bingo[i][j] = rand() % 75 + 1;
        }
    }

    // Print the bingo card
    printf("Bingo Card:\n");
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            printf("%d ", bingo[i][j]);
        }
        printf("\n");
    }

    // Call out the numbers
    printf("\nThe game begins!\n");
    for (k = 1; k <= 75; k++) {
        count++;
        if (count == 5) {
            printf("\nRound %d:\n", k / 15 + 1);
            count = 0;
        }
        called_numbers[k - 1] = k;
        printf("%d ", k);
        fflush(stdout);
        usleep(100000);
        if (k == 15 || k == 30 || k == 45 || k == 60 || k == 75) {
            printf("\n");
        }
    }

    // Check for a winner
    int win = 0;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (bingo[i][j] == called_numbers[j * 5 + i]) {
                win++;
            }
        }
    }
    if (win == 25) {
        printf("\nBingo! You win!\n");
    } else {
        printf("\nSorry, you didn't win this time.\n");
    }

    return 0;
}