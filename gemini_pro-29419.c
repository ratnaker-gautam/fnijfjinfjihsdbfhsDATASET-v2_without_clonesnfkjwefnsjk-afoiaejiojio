//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of transactions and items
#define MAX_TRANSACTIONS 1000
#define MAX_ITEMS 100

// Define the structure of a transaction
typedef struct {
    int num_items;
    int items[MAX_ITEMS];
} transaction;

// Define the structure of a dataset
typedef struct {
    int num_transactions;
    transaction transactions[MAX_TRANSACTIONS];
} dataset;

// Read a dataset from a file
dataset read_dataset(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    dataset dataset;
    dataset.num_transactions = 0;

    char line[1024];
    while (fgets(line, 1024, fp) != NULL) {
        transaction transaction;
        transaction.num_items = 0;

        char *token = strtok(line, " ");
        while (token != NULL) {
            transaction.items[transaction.num_items++] = atoi(token);
            token = strtok(NULL, " ");
        }

        dataset.transactions[dataset.num_transactions++] = transaction;
    }

    fclose(fp);

    return dataset;
}

// Print a dataset
void print_dataset(dataset dataset) {
    for (int i = 0; i < dataset.num_transactions; i++) {
        transaction transaction = dataset.transactions[i];
        printf("Transaction %d: ", i + 1);
        for (int j = 0; j < transaction.num_items; j++) {
            printf("%d ", transaction.items[j]);
        }
        printf("\n");
    }
}

// Find the frequent itemsets in a dataset
int find_frequent_itemsets(dataset dataset, double min_support) {
    // Create a list of all the items in the dataset
    int num_items = 0;
    int items[MAX_ITEMS];
    for (int i = 0; i < dataset.num_transactions; i++) {
        transaction transaction = dataset.transactions[i];
        for (int j = 0; j < transaction.num_items; j++) {
            int item = transaction.items[j];
            if (!contains(items, num_items, item)) {
                items[num_items++] = item;
            }
        }
    }

    // Create a list of all the frequent itemsets
    int num_frequent_itemsets = 0;
    int frequent_itemsets[MAX_ITEMS][MAX_ITEMS];
    for (int i = 0; i < num_items; i++) {
        int itemset[MAX_ITEMS];
        itemset[0] = items[i];
        int num_transactions = count_transactions(dataset, itemset, 1);
        if ((double)num_transactions / dataset.num_transactions >= min_support) {
            frequent_itemsets[num_frequent_itemsets][0] = items[i];
            frequent_itemsets[num_frequent_itemsets++][1] = num_transactions;
        }
    }

    // Print the frequent itemsets
    for (int i = 0; i < num_frequent_itemsets; i++) {
        printf("Frequent itemset: ");
        for (int j = 0; j < frequent_itemsets[i][0]; j++) {
            printf("%d ", frequent_itemsets[i][j]);
        }
        printf("(%d)\n", frequent_itemsets[i][1]);
    }

    return num_frequent_itemsets;
}

// Check if an item is contained in a list
int contains(int *list, int num_items, int item) {
    for (int i = 0; i < num_items; i++) {
        if (list[i] == item) {
            return 1;
        }
    }
    return 0;
}

// Count the number of transactions that contain an itemset
int count_transactions(dataset dataset, int *itemset, int num_items) {
    int count = 0;
    for (int i = 0; i < dataset.num_transactions; i++) {
        transaction transaction = dataset.transactions[i];
        int match = 1;
        for (int j = 0; j < num_items; j++) {
            if (!contains(transaction.items, transaction.num_items, itemset[j])) {
                match = 0;
                break;
            }
        }
        if (match) {
            count++;
        }
    }
    return count;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <filename> <min_support>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Read the dataset from the file
    dataset dataset = read_dataset(argv[1]);

    // Find the frequent itemsets in the dataset
    double min_support = atof(argv[2]);
    int num_frequent_itemsets = find_frequent_itemsets(dataset, min_support);

    printf("Found %d frequent itemsets\n", num_frequent_itemsets);

    return 0;
}