//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_N 1000
#define MAX_VALUE 1000

int n, m;
int value[MAX_N];
int weight[MAX_N];
int dp[MAX_N][MAX_VALUE + 1];
int parent[MAX_N][MAX_VALUE + 1];

int knapSack(int i, int w) {
    if (i == n || w == 0)
        return 0;

    if (dp[i][w]!= -1)
        return dp[i][w];

    int include = value[i] + knapSack(i + 1, w - weight[i]);
    int exclude = knapSack(i + 1, w);

    if (include > exclude) {
        dp[i][w] = include;
        parent[i][w] = 1;
    } else {
        dp[i][w] = exclude;
        parent[i][w] = 0;
    }

    return dp[i][w];
}

void printSolution(int i, int w) {
    if (i == n || w == 0)
        return;

    if (parent[i][w] == 1) {
        printf("%d ", i);
        printSolution(i + 1, w - weight[i]);
    } else {
        printSolution(i + 1, w);
    }
}

int main() {
    scanf("%d %d", &n, &m);

    for (int i = 0; i < n; i++) {
        scanf("%d %d", &value[i], &weight[i]);
    }

    memset(dp, -1, sizeof(dp));
    memset(parent, 0, sizeof(parent));

    int maxValue = knapSack(0, m);

    printf("Maximum value: %d\n", maxValue);

    printSolution(0, m);

    return 0;
}