//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_LINES 1000

// Structure to store item frequencies
typedef struct {
    char item[50]; // Item name
    int count;     // Frequency of the item
} ItemFrequency;

// Function declarations
void readTransactions(const char *filename, char transactions[MAX_LINES][MAX_ITEMS][50], int *lineCount);
void processTransactions(char transactions[MAX_LINES][MAX_ITEMS][50], int lineCount, ItemFrequency frequencies[], int *frequencyCount);
void printFrequencies(ItemFrequency frequencies[], int frequencyCount);

int main() {
    char transactions[MAX_LINES][MAX_ITEMS][50]; // Store transactions
    int lineCount = 0;                // Count of lines in the transactions
    ItemFrequency frequencies[MAX_ITEMS]; // Storage for item frequencies
    int frequencyCount = 0;           // Number of unique items

    // Read transactions from the file
    readTransactions("transactions.txt", transactions, &lineCount);

    // Process transactions to find item frequencies
    processTransactions(transactions, lineCount, frequencies, &frequencyCount);

    // Print the frequencies
    printFrequencies(frequencies, frequencyCount);

    return 0;
}

// Function to read transactions from a file
void readTransactions(const char *filename, char transactions[MAX_LINES][MAX_ITEMS][50], int *lineCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }
    
    char line[256];
    while (fgets(line, sizeof(line), file) && *lineCount < MAX_LINES) {
        char *token = strtok(line, ",");
        int itemCount = 0;
        while (token && itemCount < MAX_ITEMS) {
            strcpy(transactions[*lineCount][itemCount], token);
            token = strtok(NULL, ",");
            itemCount++;
        }
        (*lineCount)++;
    }
    fclose(file);
}

// Function to process transactions and count frequencies
void processTransactions(char transactions[MAX_LINES][MAX_ITEMS][50], int lineCount, ItemFrequency frequencies[], int *frequencyCount) {
    for (int i = 0; i < lineCount; i++) {
        for (int j = 0; j < MAX_ITEMS && strlen(transactions[i][j]) > 0; j++) {
            char *item = transactions[i][j];
            int found = 0;

            for (int k = 0; k < *frequencyCount; k++) {
                if (strcmp(frequencies[k].item, item) == 0) {
                    frequencies[k].count++;
                    found = 1;
                    break;
                }
            }

            // If item was not found, add it to the frequencies
            if (!found && *frequencyCount < MAX_ITEMS) {
                strcpy(frequencies[*frequencyCount].item, item);
                frequencies[*frequencyCount].count = 1;
                (*frequencyCount)++;
            }
        }
    }
}

// Function to print item frequencies
void printFrequencies(ItemFrequency frequencies[], int frequencyCount) {
    printf("Item Frequencies:\n");
    for (int i = 0; i < frequencyCount; i++) {
        printf("%s: %d\n", frequencies[i].item, frequencies[i].count);
    }
}