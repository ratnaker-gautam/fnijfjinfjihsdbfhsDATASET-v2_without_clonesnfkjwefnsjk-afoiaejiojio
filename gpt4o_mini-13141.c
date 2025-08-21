//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_PRODUCTS 100
#define MAX_CATEGORY_LENGTH 50

typedef struct {
    char category[MAX_CATEGORY_LENGTH];
    double total_sales;
} ProductCategory;

int find_category_index(ProductCategory categories[], int count, const char *category) {
    for (int i = 0; i < count; i++) {
        if (strcmp(categories[i].category, category) == 0) {
            return i;
        }
    }
    return -1;
}

void add_to_category(ProductCategory categories[], int *count, const char *category, double sales) {
    int index = find_category_index(categories, *count, category);
    if (index == -1) {
        // New category
        strcpy(categories[*count].category, category);
        categories[*count].total_sales = sales;
        (*count)++;
    } else {
        // Existing category
        categories[index].total_sales += sales;
    }
}

void print_summary(ProductCategory categories[], int count) {
    printf("Sales Summary:\n");
    printf("%-30s %10s\n", "Category", "Total Sales");
    printf("-------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-30s $%9.2f\n", categories[i].category, categories[i].total_sales);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <datafile.csv>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    ProductCategory categories[MAX_PRODUCTS];
    int category_count = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        char category[MAX_CATEGORY_LENGTH];
        double sales;

        // Tokenizing the line
        char *token = strtok(line, ",");
        if (token) {
            strncpy(category, token, MAX_CATEGORY_LENGTH);
            category[MAX_CATEGORY_LENGTH - 1] = '\0'; // Ensure null-termination
        }

        token = strtok(NULL, ",");
        if (token) {
            sales = strtod(token, NULL);
            if (sales < 0) {
                fprintf(stderr, "Warning: Negative sales value found in category '%s'. Skipping...\n", category);
                continue;
            }
        } else {
            fprintf(stderr, "Error: Insufficient data in CSV line: %s", line);
            continue;
        }

        add_to_category(categories, &category_count, category, sales);
    }

    fclose(file);

    print_summary(categories, category_count);

    return EXIT_SUCCESS;
}