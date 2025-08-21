//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000

typedef struct {
    int value;
    int size;
} Coin;

void initialize(Coin coins[], int numCoins) {
    int i;
    for (i = 0; i < numCoins; i++) {
        coins[i].value = 0;
        coins[i].size = 0;
    }
}

int compare(const void *a, const void *b) {
    Coin coinA = *(Coin *)a;
    Coin coinB = *(Coin *)b;
    if (coinA.value > coinB.value) {
        return 1;
    } else if (coinA.value < coinB.value) {
        return -1;
    }
    return 0;
}

void merge(Coin coins[], int left, int mid, int right) {
    int i, j, k;
    Coin temp[MAX_SIZE];
    i = left;
    j = mid + 1;
    k = 0;
    while (i <= mid && j <= right) {
        if (coins[i].value > coins[j].value) {
            temp[k++] = coins[i++];
        } else {
            temp[k++] = coins[j++];
        }
    }
    while (i <= mid) {
        temp[k++] = coins[i++];
    }
    while (j <= right) {
        temp[k++] = coins[j++];
    }
    for (i = left; i <= right; i++) {
        coins[i] = temp[i - left];
    }
}

void mergeSort(Coin coins[], int left, int right) {
    int mid;
    if (left < right) {
        mid = left + (right - left) / 2;
        mergeSort(coins, left, mid);
        mergeSort(coins, mid + 1, right);
        merge(coins, left, mid, right);
    }
}

int main() {
    int numCoins;
    scanf("%d", &numCoins);
    Coin coins[numCoins];
    int i;
    for (i = 0; i < numCoins; i++) {
        scanf("%d", &coins[i].value);
        coins[i].size = strlen(coins[i].value) - 1;
    }
    mergeSort(coins, 0, numCoins - 1);
    for (i = 0; i < numCoins; i++) {
        printf("%d\n", coins[i].value);
    }
    return 0;
}