//Falcon-180B DATASET v1.0 Category: Data mining ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_ITEMS 1000
#define MAX_CATEGORIES 10
#define MAX_CATEGORY_NAME_LENGTH 50

typedef struct {
    char name[MAX_CATEGORY_NAME_LENGTH];
    int count;
} Category;

int main() {
    FILE *fp;
    char line[MAX_ITEMS];
    int i, j, k;
    Category categories[MAX_CATEGORIES];

    // Initialize all categories to zero
    for (i = 0; i < MAX_CATEGORIES; i++) {
        categories[i].count = 0;
        strcpy(categories[i].name, "");
    }

    // Open the input file
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read the input file line by line
    while (fgets(line, MAX_ITEMS, fp)!= NULL) {
        // Split the line into words
        char *word = strtok(line, " ");
        while (word!= NULL) {
            // Check if the word is a category
            for (i = 0; i < MAX_CATEGORIES; i++) {
                if (strcmp(word, categories[i].name) == 0) {
                    // Increment the count for the category
                    categories[i].count++;
                    break;
                }
            }
            // If the word is not a category, it is an item
            if (i == MAX_CATEGORIES) {
                // Check if the maximum number of categories has been reached
                if (categories[MAX_CATEGORIES - 1].count == 0) {
                    // If so, assign the word as a new category
                    strcpy(categories[MAX_CATEGORIES - 1].name, word);
                    categories[MAX_CATEGORIES - 1].count = 1;
                }
            }
            word = strtok(NULL, " ");
        }
    }

    // Close the input file
    fclose(fp);

    // Print the results
    printf("Category\tCount\n");
    for (i = 0; i < MAX_CATEGORIES; i++) {
        if (categories[i].count > 0) {
            printf("%s\t%d\n", categories[i].name, categories[i].count);
        }
    }

    return 0;
}