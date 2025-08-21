//Falcon-180B DATASET v1.0 Category: Data mining ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CATEGORIES 10

// Data structure to store items and their categories
typedef struct {
    char name[50];
    int category;
} Item;

// Function to read input data from a file
void readData(Item* items, int numItems) {
    FILE* fp;
    char line[100];

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open data file.\n");
        exit(1);
    }

    for (int i = 0; i < numItems; i++) {
        fgets(line, sizeof(line), fp);
        strcpy(items[i].name, line);
        items[i].category = i % MAX_CATEGORIES;
    }

    fclose(fp);
}

// Function to print the frequency of each category
void printFrequencies(int* frequencies, int numCategories) {
    for (int i = 0; i < numCategories; i++) {
        printf("%d: %d\n", i, frequencies[i]);
    }
}

int main() {
    Item items[MAX_ITEMS];

    // Read input data from file
    readData(items, MAX_ITEMS);

    // Initialize frequency count array
    int frequencies[MAX_CATEGORIES] = {0};

    // Count the frequency of each category
    for (int i = 0; i < MAX_ITEMS; i++) {
        frequencies[items[i].category]++;
    }

    // Print the frequency of each category
    printFrequencies(frequencies, MAX_CATEGORIES);

    return 0;
}