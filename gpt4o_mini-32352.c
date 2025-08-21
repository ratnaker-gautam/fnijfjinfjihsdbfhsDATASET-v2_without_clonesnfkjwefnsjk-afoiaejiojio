//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_TRANSACTIONS 100
#define MIN_SUPPORT 2

typedef struct {
    int items[MAX_ITEMS];
    int size;
} Itemset;

typedef struct {
    Itemset itemsets[MAX_ITEMS];
    int count;
} FrequentItemsets;

FrequentItemsets frequentItemsets;

void initFrequentItemsets() {
    frequentItemsets.count = 0;
}

void addItemset(int *items, int size) {
    if (frequentItemsets.count < MAX_ITEMS) {
        for (int i = 0; i < size; i++) {
            frequentItemsets.itemsets[frequentItemsets.count].items[i] = items[i];
        }
        frequentItemsets.itemsets[frequentItemsets.count].size = size;
        frequentItemsets.count++;
    }
}

int countSupport(int transactions[][MAX_ITEMS], int transactionCount, Itemset *itemset) {
    int supportCount = 0;
    for (int i = 0; i < transactionCount; i++) {
        int match = 1;
        for (int j = 0; j < itemset->size; j++) {
            int found = 0;
            for (int k = 0; k < MAX_ITEMS && transactions[i][k] != -1; k++) {
                if (transactions[i][k] == itemset->items[j]) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                match = 0;
                break;
            }
        }
        if (match) {
            supportCount++;
        }
    }
    return supportCount;
}

void generateFrequentItemsets(int transactions[][MAX_ITEMS], int transactionCount, int size) {
    for (int i = 1; i <= size; i++) {
        for (int j = 0; j < frequentItemsets.count; j++) {
            if (frequentItemsets.itemsets[j].size == i) {
                int supportCount = countSupport(transactions, transactionCount, &frequentItemsets.itemsets[j]);
                if (supportCount >= MIN_SUPPORT) {
                    printf("Frequent Itemset: {");
                    for (int k = 0; k < frequentItemsets.itemsets[j].size; k++) {
                        printf("%d", frequentItemsets.itemsets[j].items[k]);
                        if (k < frequentItemsets.itemsets[j].size - 1) {
                            printf(", ");
                        }
                    }
                    printf("} - Support: %d\n", supportCount);
                }
            }
        }
    }
}

void generateCandidateItemsets(int transactions[][MAX_ITEMS], int transactionCount) {
    int items[MAX_ITEMS] = {0};
    for (int i = 0; i < transactionCount; i++) {
        for (int j = 0; j < MAX_ITEMS && transactions[i][j] != -1; j++) {
            items[transactions[i][j]] = 1;
        }
    }
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i] == 1) {
            addItemset((int[]){i}, 1);
        }
    }
}

int main() {
    int transactions[MAX_TRANSACTIONS][MAX_ITEMS] = {
        {1, 2, 3, -1},
        {2, 3, 4, -1},
        {1, 4, -1},
        {2, 4, 5, -1},
        {1, 2, 4, -1},
        {2, 3, -1},
        {1, 3, 5, -1},
        {-1}
    };
    int transactionCount = 7;

    initFrequentItemsets();
    generateCandidateItemsets(transactions, transactionCount);
    generateFrequentItemsets(transactions, transactionCount, MAX_ITEMS);

    return 0;
}