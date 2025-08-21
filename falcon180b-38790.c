//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

int main() {
    int n, i, j, k, sum, max_sum, pos;
    int arr[MAX_SIZE];
    int dp[MAX_SIZE];

    srand(time(NULL));
    n = rand() % MAX_SIZE + 1;

    for (i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    for (i = 0; i < n; i++) {
        dp[i] = arr[i];
        for (j = 0; j < i; j++) {
            if (dp[j] + arr[i] > dp[i]) {
                dp[i] = dp[j] + arr[i];
            }
        }
    }

    max_sum = dp[0];
    pos = 0;
    for (i = 1; i < n; i++) {
        if (dp[i] > max_sum) {
            max_sum = dp[i];
            pos = i;
        }
    }

    printf("The maximum sum is: %d\n", max_sum);

    for (k = pos; k >= 0; k--) {
        if (dp[k] == max_sum) {
            printf("The elements that contribute to the maximum sum are: ");
            for (j = k; j < pos; j++) {
                printf("%d ", arr[j]);
            }
            printf("\n");
            break;
        }
    }

    return 0;
}