//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: secure
#include <stdio.h>
#include <stdlib.h>

#define MAX 1000

int main() {
    int n, i, j, k, sum, max_sum = 0, index;
    int arr[MAX];
    int dp[MAX][MAX];

    // Initializing dp array
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            dp[i][j] = 0;
        }
    }

    // Reading input
    printf("Enter the number of elements: ");
    scanf("%d", &n);

    printf("Enter the elements:\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Filling dp array
    for (i = 0; i < n; i++) {
        dp[i][0] = arr[i];
    }

    for (i = 1; i < n; i++) {
        for (j = 0; j < i; j++) {
            if (dp[j][i - 1] + arr[i] > dp[i][i - 1]) {
                dp[i][i - 1] = dp[j][i - 1] + arr[i];
            }
        }
    }

    // Finding the maximum sum
    max_sum = dp[n - 1][n - 1];

    // Finding the index of the maximum sum
    index = n - 1;

    for (i = n - 2; i >= 0; i--) {
        if (dp[i][n - 1] == max_sum) {
            index = i;
            break;
        }
    }

    // Printing the maximum sum and its index
    printf("The maximum sum is %d and its index is %d\n", max_sum, index);

    // Printing the dp array
    printf("The dp array is:\n");
    for (i = 0; i <= n - 1; i++) {
        for (j = 0; j <= n - 1; j++) {
            printf("%d ", dp[i][j]);
        }
        printf("\n");
    }

    return 0;
}