//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    srand(time(NULL));

    int n = 10;
    int i, j, k, l, m, n1, n2, n3, n4, n5, n6, n7, n8, n9, n10;
    int num[n];
    int bingo_num[n];
    int bingo_count = 0;
    int num_remain = n;

    for (i = 0; i < n; i++) {
        num[i] = rand() % 10;
        bingo_num[i] = 0;
    }

    printf("Starting the game...\n");
    printf("Numbers:\n");
    for (i = 0; i < n; i++) {
        printf("%d\t", num[i]);
    }
    printf("\n");

    for (i = 0; i < n; i++) {
        j = num[i];
        printf("Drawing number %d...\n", j);
        printf("Numbers:\n");
        for (k = 0; k < n; k++) {
            printf("%d\t", num[k]);
        }
        printf("\n");

        if (j == num[i]) {
            bingo_num[i] = 1;
        }
        if (j == num[i] && bingo_num[i] == 1) {
            bingo_count++;
            num_remain--;
            printf("Bingo! %d numbers remain.\n", num_remain);
            printf("Numbers:\n");
            for (l = 0; l < n; l++) {
                printf("%d\t", num[l]);
            }
            printf("\n");
            printf("Total BINGO's: %d\n", bingo_count);
            printf("Numbers:\n");
            for (k = 0; k < n; k++) {
                printf("%d\t", num[k]);
            }
            printf("\n");
        } else {
            printf("Number %d is not drawn.\n", j);
        }
    }

    printf("Game over.\n");
    printf("Numbers:\n");
    for (i = 0; i < n; i++) {
        printf("%d\t", num[i]);
    }
    printf("\n");

    return 0;
}