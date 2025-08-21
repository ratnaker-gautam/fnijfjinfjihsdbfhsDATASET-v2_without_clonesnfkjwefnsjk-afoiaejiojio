//Falcon-180B DATASET v1.0 Category: Data mining ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_CATEGORIES 100
#define MAX_CATEGORY_LENGTH 50

typedef struct {
    char name[MAX_CATEGORY_LENGTH];
    int count;
} Category;

int main() {
    char filename[MAX_CATEGORY_LENGTH];
    FILE *fp;
    char line[MAX_CATEGORY_LENGTH];
    int i, j, category_count = 0;
    Category categories[MAX_CATEGORIES];
    int item_count = 0;
    int *items = (int *)malloc(MAX_ITEMS * sizeof(int)); // Allocate memory for items

    // Initialize categories
    for (i = 0; i < MAX_CATEGORIES; i++) {
        categories[i].name[0] = '\0';
        categories[i].count = 0;
    }

    // Prompt user for filename
    printf("Enter filename: ");
    scanf("%s", filename);

    // Open file for reading
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    // Read categories from file
    while (fgets(line, MAX_CATEGORY_LENGTH, fp)!= NULL) {
        if (line[0] == '\n' || line[0] == '\r') {
            continue;
        }
        if (category_count >= MAX_CATEGORIES) {
            printf("Error: too many categories.\n");
            exit(1);
        }
        strcpy(categories[category_count].name, line);
        categories[category_count].count = 0;
        category_count++;
    }
    fclose(fp);

    // Read items and categorize them
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }
    while (fgets(line, MAX_CATEGORY_LENGTH, fp)!= NULL) {
        if (line[0] == '\n' || line[0] == '\r') {
            continue;
        }
        for (i = 0; i < MAX_CATEGORIES; i++) {
            if (strstr(line, categories[i].name)!= NULL) {
                categories[i].count++;
                items[item_count] = i;
                item_count++;
                break;
            }
        }
        if (item_count >= MAX_ITEMS) {
            printf("Error: too many items.\n");
            exit(1);
        }
    }
    fclose(fp);

    // Print results
    printf("Category\t\tCount\n");
    for (i = 0; i < MAX_CATEGORIES; i++) {
        if (categories[i].count > 0) {
            printf("%s\t\t%d\n", categories[i].name, categories[i].count);
        }
    }

    return 0;
}