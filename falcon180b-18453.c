//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 5 // number of items
#define M 3 // number of containers

int main() {
    int val[N] = { 10, 20, 30, 40, 50 }; // value of each item
    int wt[N] = { 2, 3, 4, 5, 6 }; // weight of each item
    int W = 10; // weight limit of each container
    int n, i, j;
    int dp[M + 1][W + 1]; // dynamic programming table
    int item[M + 1]; // container selection array
    int profit[M + 1]; // maximum profit for each container
    srand(time(NULL));

    // initialize dynamic programming table
    for (i = 0; i <= M; i++) {
        for (j = 0; j <= W; j++) {
            dp[i][j] = 0;
        }
    }

    // initialize container selection array
    for (i = 0; i <= M; i++) {
        item[i] = 0;
    }

    // initialize maximum profit array
    for (i = 0; i <= M; i++) {
        profit[i] = 0;
    }

    // generate random permutation of items
    for (n = 0; n < N; n++) {
        int r = rand() % N;
        int temp = val[n];
        val[n] = val[r];
        val[r] = temp;
        int temp2 = wt[n];
        wt[n] = wt[r];
        wt[r] = temp2;
    }

    // fill dynamic programming table
    for (i = 0; i <= M; i++) {
        for (j = 0; j <= W; j++) {
            for (n = 0; n < N; n++) {
                if (wt[n] <= j) {
                    if (dp[i][j] < dp[i][j - wt[n]] + val[n]) {
                        dp[i][j] = dp[i][j - wt[n]] + val[n];
                        item[i] = n;
                    }
                }
            }
            if (dp[i][j]!= 0) {
                profit[i] += dp[i][j];
            }
        }
    }

    // print maximum profit for each container
    for (i = 1; i <= M; i++) {
        printf("Container %d: $%d\n", i, profit[i]);
    }

    return 0;
}