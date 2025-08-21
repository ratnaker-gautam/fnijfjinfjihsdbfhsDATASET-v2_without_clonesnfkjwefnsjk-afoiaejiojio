//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of transactions and items
#define MAX_TRANSACTIONS 1000
#define MAX_ITEMS 100

// Define the structure of a transaction
typedef struct {
    int id;
    int num_items;
    int items[MAX_ITEMS];
} transaction;

// Define the structure of a database
typedef struct {
    int num_transactions;
    transaction transactions[MAX_TRANSACTIONS];
} database;

// Read a database from a file
database read_database(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    database db;
    db.num_transactions = 0;

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        transaction t;
        t.id = db.num_transactions;
        t.num_items = 0;

        char *item = strtok(line, " ");
        while (item != NULL) {
            t.items[t.num_items++] = atoi(item);
            item = strtok(NULL, " ");
        }

        db.transactions[db.num_transactions++] = t;
    }

    fclose(fp);

    return db;
}

// Print a database to the console
void print_database(database db) {
    for (int i = 0; i < db.num_transactions; i++) {
        transaction t = db.transactions[i];
        printf("Transaction %d: ", t.id);
        for (int j = 0; j < t.num_items; j++) {
            printf("%d ", t.items[j]);
        }
        printf("\n");
    }
}

// Find the frequent itemsets in a database using the Apriori algorithm
void apriori(database db, int min_support) {
    // Create a list of all 1-itemsets
    int num_1_itemsets = 0;
    int **one_item = (int**)malloc((sizeof(int*))*(db.num_transactions));
    for(int i=0;i<db.num_transactions;i++){
		one_item[i] = (int*)malloc((sizeof(int))*(db.transactions[i].num_items));
	}
    for (int i = 0; i < db.num_transactions; i++) {
        for (int j = 0; j < db.transactions[i].num_items; j++) {
            int item = db.transactions[i].items[j];
            if (item >= num_1_itemsets) {
                num_1_itemsets = item + 1;
            }
            one_item[i][j]=item;
        }
    }

    // Create a list of all frequent itemsets
    int num_frequent_itemsets = 0;
    int **frequent_itemsets = (int**)malloc((sizeof(int*))*(num_1_itemsets+1));
    for(int i=0;i<num_1_itemsets+1;i++){
		frequent_itemsets[i] = (int*)malloc((sizeof(int))*(db.num_transactions));
	}
    for (int i = 0; i < num_1_itemsets; i++) {
        int count = 0;
        for (int j = 0; j < db.num_transactions; j++) {
            int found = 0;
            for (int k = 0; k < db.transactions[j].num_items; k++) {
                if (db.transactions[j].items[k] == i) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                count++;
            }
        }
        if (count >= min_support) {
            frequent_itemsets[num_frequent_itemsets][0] = i;
            frequent_itemsets[num_frequent_itemsets][1] = count;
            num_frequent_itemsets++;
        }
    }

    // Create a list of all candidate itemsets
    int num_candidate_itemsets = 0;
    int **candidate_itemsets = (int**)malloc((sizeof(int*))*(num_frequent_itemsets+1));
    for(int i=0;i<num_frequent_itemsets+1;i++){
		candidate_itemsets[i] = (int*)malloc((sizeof(int))*(db.num_transactions));
	}
    for (int i = 0; i < num_frequent_itemsets; i++) {
        for (int j = i + 1; j < num_frequent_itemsets; j++) {
            int *itemset = (int*)malloc((sizeof(int))*(db.num_transactions));
            int num_items = 0;
            for (int k = 0; k < frequent_itemsets[i][0]; k++) {
                itemset[num_items++] = frequent_itemsets[i][k];
            }
            for (int k = 0; k < frequent_itemsets[j][0]; k++) {
                itemset[num_items++] = frequent_itemsets[j][k];
            }
            candidate_itemsets[num_candidate_itemsets][0] = num_items;
            for (int k = 0; k < num_items; k++) {
                candidate_itemsets[num_candidate_itemsets][k + 1] = itemset[k];
            }
            num_candidate_itemsets++;
            free(itemset);
        }
    }

    // Create a list of all frequent itemsets
    for (int i = 0; i < num_candidate_itemsets; i++) {
        int count = 0;
        for (int j = 0; j < db.num_transactions; j++) {
            int found = 1;
            for (int k = 1; k < candidate_itemsets[i][0]; k++) {
                int found_item = 0;
                for (int l = 0; l < db.transactions[j].num_items; l++) {
                    if (db.transactions[j].items[l] == candidate_itemsets[i][k]) {
                        found_item = 1;
                        break;
                    }
                }
                if (!found_item) {
                    found = 0;
                    break;
                }
            }
            if (found) {
                count++;
            }
        }
        if (count >= min_support) {
            frequent_itemsets[num_frequent_itemsets][0] = candidate_itemsets[i][0];
            for (int k = 1; k < candidate_itemsets[i][0]; k++) {
                frequent_itemsets[num_frequent_itemsets][k] = candidate_itemsets[i][k];
            }
            num_frequent_itemsets++;
        }
    }

    // Print the frequent itemsets to the console
    for (int i = 0; i < num_frequent_itemsets; i++) {
        printf("Frequent itemset %d: ", i);
        for (int j = 1; j <= frequent_itemsets[i][0]; j++) {
            printf("%d ", frequent_itemsets[i][j]);
        }
        printf("\n");
    }
}

// main function
int main() {
    // Read the database from a file
    database db = read_database("database.txt");

    // Print the database to the console
    print_database(db);

    // Find the frequent itemsets in the database using the Apriori algorithm
    apriori(db, 2);

    return 0;
}