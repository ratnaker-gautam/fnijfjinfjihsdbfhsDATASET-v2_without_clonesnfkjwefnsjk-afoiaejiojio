//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_SIZE 100

int main() {
    int n;
    int val[MAX_SIZE];
    int wt[MAX_SIZE];
    int W = 50;
    int i, j;
    int sum = 0;
    int count = 0;
    int profit[MAX_SIZE];
    int index;

    // initialize all weights to 0
    for (i = 0; i < MAX_SIZE; i++) {
        wt[i] = 0;
    }

    // read number of items
    printf("Enter number of items: ");
    scanf("%d", &n);

    // read profit and weight for each item
    printf("Enter profit and weight for each item:\n");
    for (i = 0; i < n; i++) {
        scanf("%d %d", &val[i], &wt[i]);
    }

    // apply greedy algorithm
    for (i = 0; i < n; i++) {
        if (wt[i] <= W) {
            sum += val[i];
            count++;
            W -= wt[i];
        }
    }

    // calculate profit per unit weight
    for (i = 0; i < n; i++) {
        profit[i] = (double)val[i] / wt[i];
    }

    // sort items by profit per unit weight
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (profit[j] > profit[i]) {
                index = i;
                i = j;
                j = index;
            }
        }
    }

    // print selected items and total profit
    printf("Selected items:\n");
    for (i = 0; i < count; i++) {
        printf("%d\n", i);
    }

    printf("Total profit: %d\n", sum);

    return 0;
}