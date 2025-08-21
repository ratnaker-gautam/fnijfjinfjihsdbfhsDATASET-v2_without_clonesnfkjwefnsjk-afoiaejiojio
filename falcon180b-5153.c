//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int i, j, k, n, m, count = 0;
    int bingo[5][5];
    int nums[75];
    int player[5][5];
    int flag = 0;
    char again;

    srand(time(0));

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            bingo[i][j] = rand() % 75 + 1;
        }
    }

    printf("\n\n");
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            printf("%2d ", bingo[i][j]);
        }
        printf("\n");
    }

    for (i = 0; i < 75; i++) {
        do {
            k = rand() % 75 + 1;
        } while (k == i);
        nums[i] = k;
    }

    do {
        printf("\nDo you want to play again? (y/n): ");
        scanf("%s", &again);
    } while (again!= 'y' && again!= 'n');

    while (again == 'y') {
        count = 0;
        printf("\n\n");
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                if (bingo[i][j] == nums[count]) {
                    player[i][j] = nums[count];
                    count++;
                }
            }
        }

        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                printf("%2d ", player[i][j]);
            }
            printf("\n");
        }

        flag = 0;
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                if (player[i][j] == 0) {
                    flag = 1;
                    break;
                }
            }
            if (flag == 1) {
                break;
            }
        }

        if (flag == 0) {
            printf("\nCongratulations! You won!\n");
        } else {
            printf("\nSorry, you lost.\n");
        }

        printf("\nDo you want to play again? (y/n): ");
        scanf("%s", &again);
    }

    return 0;
}