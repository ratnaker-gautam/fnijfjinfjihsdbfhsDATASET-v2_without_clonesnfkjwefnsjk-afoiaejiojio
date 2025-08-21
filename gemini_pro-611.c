//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: retro
// Welcome to the Retro Data Mining Emporium, where we delve into the depths of yore!

#include <stdio.h>
#include <stdlib.h>

// Behold, our trusty steed, the Transaction!
typedef struct Transaction {
    int id;
    int time;
    char* items;
} Transaction;

// Now, let's create our humble Transaction Emporium!
Transaction* transactions;
int numTransactions;

// The fabled Apriori Algorithm, a cornerstone of Frequent Itemset Mining!
void Apriori(int minSupport) {
    // Begin the tale with empty baskets (candidates)
    int numCandidates = 0;
    Transaction** candidates = NULL;

    // Level 1: Find all single-item candidates
    candidates = malloc(sizeof(Transaction*) * numTransactions);
    for (int i = 0; i < numTransactions; i++) {
        candidates[i] = &transactions[i];
        numCandidates++;
    }

    int level = 1;
    while (numCandidates > 0) {
        // Tally the support counts for each candidate
        int* supports = calloc(numCandidates, sizeof(int));
        for (int i = 0; i < numCandidates; i++) {
            for (int j = 0; j < numTransactions; j++) {
                if (strstr(transactions[j].items, candidates[i]->items)) {
                    supports[i]++;
                }
            }
        }

        // Befriend only the frequent candidates!
        Transaction** frequentCandidates = NULL;
        int numFrequentCandidates = 0;
        for (int i = 0; i < numCandidates; i++) {
            if (supports[i] >= minSupport) {
                frequentCandidates = realloc(frequentCandidates, sizeof(Transaction*) * (numFrequentCandidates + 1));
                frequentCandidates[numFrequentCandidates] = candidates[i];
                numFrequentCandidates++;
            }
        }
        free(supports);

        // Level up!
        level++;

        // Generate candidate itemsets for the next level
        candidates = NULL;
        numCandidates = 0;
        for (int i = 0; i < numFrequentCandidates; i++) {
            for (int j = i + 1; j < numFrequentCandidates; j++) {
                char* newItems = malloc(strlen(frequentCandidates[i]->items) + strlen(frequentCandidates[j]->items) + 2);
                sprintf(newItems, "%s,%s", frequentCandidates[i]->items, frequentCandidates[j]->items);
                Transaction* newCandidate = malloc(sizeof(Transaction));
                newCandidate->items = newItems;
                candidates = realloc(candidates, sizeof(Transaction*) * (numCandidates + 1));
                candidates[numCandidates] = newCandidate;
                numCandidates++;
            }
        }

        // Bid farewell to the fallen candidates
        for (int i = 0; i < numFrequentCandidates; i++) {
            free(frequentCandidates[i]);
        }
        free(frequentCandidates);
    }
}

int main() {
    // Open the dusty tomes of our data file
    FILE* fp = fopen("transactions.txt", "r");
    if (fp == NULL) {
        printf("Alas, our data file is but a figment of our imagination!\n");
        return 1;
    }

    // Tally the transactions and their contents
    numTransactions = 0;
    char line[256];
    while (fgets(line, sizeof(line), fp)) {
        numTransactions++;
    }
    rewind(fp);

    // Craft our Transaction Emporium
    transactions = malloc(sizeof(Transaction) * numTransactions);
    for (int i = 0; i < numTransactions; i++) {
        fscanf(fp, "%d,%d,%s", &transactions[i].id, &transactions[i].time, line);
        transactions[i].items = strdup(line);
    }
    fclose(fp);

    // Set the minimum support threshold
    int minSupport;
    printf("Enter the minimum support threshold (as a percentage): ");
    scanf("%d", &minSupport);

    // Behold, the fruits of our labor!
    Apriori(minSupport);

    // Release our humble abode
    for (int i = 0; i < numTransactions; i++) {
        free(transactions[i].items);
    }
    free(transactions);

    return 0;
}