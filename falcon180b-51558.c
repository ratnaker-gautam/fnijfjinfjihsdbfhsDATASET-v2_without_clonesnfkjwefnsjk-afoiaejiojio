//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int n, i, j, k, l;
    char pole[50];
    printf("Enter the number of disks: ");
    scanf("%d", &n);
    printf("Enter the starting pole (A/B/C): ");
    scanf("%s", pole);
    printf("Enter the ending pole (A/B/C): ");
    scanf("%s", pole);
    printf("Enter the auxiliary pole (A/B/C): ");
    scanf("%s", pole);
    printf("\n");
    system("clear");
    printf("Tower of Hanoi\n");
    printf("-----------------\n");
    printf("Starting pole: %s\n", pole);
    printf("Ending pole: %s\n", pole);
    printf("Auxiliary pole: %s\n", pole);
    printf("\n");
    for (l = 1; l <= n; l++) {
        printf("Move disk %d from %s to %s\n", l, pole, pole);
        for (k = 1; k <= l - 1; k++) {
            for (j = 1; j <= l - k; j++) {
                printf(" ");
            }
            printf("* ");
        }
        printf("\n");
        for (i = l; i <= n; i++) {
            printf("Move disk %d from %s to %s\n", i, pole, pole);
            for (j = 1; j <= i - 1; j++) {
                printf(" ");
            }
            printf("* ");
        }
        printf("\n");
        for (k = n; k >= l; k--) {
            printf("Move disk %d from %s to %s\n", k, pole, pole);
            for (j = 1; j <= k - 1; j++) {
                printf(" ");
            }
            printf("* ");
        }
        printf("\n");
    }
    printf("\n");
    printf("Total number of moves: %d\n", (int)pow(2.0, n) - 1);
    printf("Total number of disks moved: %d\n", (int)pow(3.0, n) - 1);
    printf("\n");
    system("pause");
    return 0;
}