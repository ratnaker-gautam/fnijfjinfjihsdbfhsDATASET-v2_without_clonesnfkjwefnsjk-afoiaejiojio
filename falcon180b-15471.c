//Falcon-180B DATASET v1.0 Category: Data mining ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 1000
#define MAX_CATEGORIES 10
#define MAX_TRANSACTIONS 100000

struct item {
    char name[20];
    int category;
};

struct transaction {
    int num_items;
    struct item items[MAX_ITEMS];
};

int main() {
    srand(time(NULL));

    // Generate random items
    struct item items[MAX_ITEMS];
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].category = rand() % MAX_CATEGORIES;
        sprintf(items[i].name, "Item %d", i + 1);
    }

    // Generate random transactions
    struct transaction transactions[MAX_TRANSACTIONS];
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        transactions[i].num_items = rand() % 10 + 1;
        for (int j = 0; j < transactions[i].num_items; j++) {
            transactions[i].items[j] = items[rand() % MAX_ITEMS];
        }
    }

    // Mine frequent item sets
    int freq_itemsets[MAX_ITEMS][MAX_ITEMS] = {{0}};
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        for (int j = 0; j < transactions[i].num_items - 1; j++) {
            for (int k = j + 1; k < transactions[i].num_items; k++) {
                freq_itemsets[transactions[i].items[j].category][transactions[i].items[k].category]++;
            }
        }
    }

    // Print frequent item sets
    printf("Frequent Item Sets:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        for (int j = 0; j < MAX_ITEMS; j++) {
            if (freq_itemsets[i][j] > 0) {
                printf("(%d, %d): %d\n", i, j, freq_itemsets[i][j]);
            }
        }
    }

    return 0;
}