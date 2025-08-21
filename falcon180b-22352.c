//Falcon-180B DATASET v1.0 Category: Stock market tracker ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SYMBOLS 10
#define MAX_HISTORY 100

typedef struct {
    char symbol[10];
    float price;
    int historyIndex;
} Symbol;

Symbol symbols[MAX_SYMBOLS];
float initialPrices[MAX_SYMBOLS];
float currentPrices[MAX_SYMBOLS];
int history[MAX_SYMBOLS][MAX_HISTORY];
int historyIndex[MAX_SYMBOLS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        symbols[i].historyIndex = 0;
        strcpy(symbols[i].symbol, "SYMBOL");
        initialPrices[i] = rand() % 100;
        currentPrices[i] = initialPrices[i];
    }
}

void updatePrices() {
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        currentPrices[i] += rand() % 10 - 5;
        if (currentPrices[i] < 0) {
            currentPrices[i] = 0;
        }
    }
}

void printHistory() {
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        printf("Symbol: %s\n", symbols[i].symbol);
        printf("Initial Price: $%.2f\n", initialPrices[i]);
        printf("Current Price: $%.2f\n", currentPrices[i]);
        printf("History:\n");
        for (int j = 0; j < historyIndex[i]; j++) {
            printf("%.2f ", history[i][j]);
        }
        printf("\n");
    }
}

int main() {
    init();
    while (1) {
        updatePrices();
        printHistory();
        sleep(1);
    }
    return 0;
}