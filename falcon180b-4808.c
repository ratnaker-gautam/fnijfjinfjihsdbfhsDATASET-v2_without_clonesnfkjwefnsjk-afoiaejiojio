//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_CATEGORIES 20
#define MAX_CATEGORY_NAME_LENGTH 50
#define MAX_ITEM_NAME_LENGTH 100

typedef struct {
    char name[MAX_CATEGORY_NAME_LENGTH];
    int num_items;
    struct item_list {
        char name[MAX_ITEM_NAME_LENGTH];
        double price;
    } items[MAX_ITEMS];
} category;

int main() {
    category categories[MAX_CATEGORIES];
    int num_categories = 0;
    int current_category = 0;
    int i, j, k;
    char input[100];
    char *token;

    // Initialize categories
    for (i = 0; i < MAX_CATEGORIES; i++) {
        strcpy(categories[i].name, "");
        categories[i].num_items = 0;
    }

    // Read categories from file
    FILE *fp = fopen("categories.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open categories file.\n");
        exit(1);
    }
    while (fgets(input, 100, fp)!= NULL) {
        token = strtok(input, ",");
        strcpy(categories[num_categories].name, token);
        num_categories++;
    }
    fclose(fp);

    // Read items from file
    for (i = 0; i < num_categories; i++) {
        fp = fopen(categories[i].name, "r");
        if (fp == NULL) {
            printf("Error: Unable to open %s file.\n", categories[i].name);
            exit(1);
        }
        while (fgets(input, 100, fp)!= NULL) {
            token = strtok(input, ",");
            strcpy(categories[i].items[current_category].name, token);
            categories[i].items[current_category].price = atof(strtok(NULL, ","));
            current_category++;
        }
        fclose(fp);
    }

    // Print categories and items
    printf("Categories:\n");
    for (i = 0; i < num_categories; i++) {
        printf("%s\n", categories[i].name);
    }

    printf("\nItems:\n");
    for (i = 0; i < num_categories; i++) {
        printf("Category: %s\n", categories[i].name);
        for (j = 0; j < categories[i].num_items; j++) {
            printf("Item %d: %s $%.2f\n", j+1, categories[i].items[j].name, categories[i].items[j].price);
        }
    }

    return 0;
}