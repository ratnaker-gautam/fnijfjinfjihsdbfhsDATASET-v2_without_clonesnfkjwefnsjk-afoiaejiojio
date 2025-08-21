//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 100
#define MAX_ITEMS 1000
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    double amount;
} ExpenseItem;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_items;
    ExpenseItem items[MAX_ITEMS];
} ExpenseCategory;

void read_categories(ExpenseCategory categories[]) {
    FILE *fp;
    char line[MAX_NAME_LENGTH];
    int i = 0;

    fp = fopen("categories.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open categories file.\n");
        exit(1);
    }

    while (fgets(line, MAX_NAME_LENGTH, fp)!= NULL) {
        if (i >= MAX_CATEGORIES) {
            printf("Error: Too many categories.\n");
            exit(1);
        }
        strcpy(categories[i].name, line);
        categories[i].num_items = 0;
        i++;
    }

    fclose(fp);
}

void read_items(ExpenseItem items[], int num_items, char category_name[]) {
    FILE *fp;
    char line[MAX_DESCRIPTION_LENGTH];
    int i = 0;

    sprintf(line, "%s.txt", category_name);
    fp = fopen(line, "r");
    if (fp == NULL) {
        printf("Error: Could not open %s file.\n", category_name);
        exit(1);
    }

    while (fgets(line, MAX_DESCRIPTION_LENGTH, fp)!= NULL) {
        if (i >= MAX_ITEMS) {
            printf("Error: Too many items in %s.\n", category_name);
            exit(1);
        }
        sscanf(line, "%s $%lf", items[i].description, &items[i].amount);
        i++;
    }

    fclose(fp);
}

void print_categories(ExpenseCategory categories[]) {
    int i;

    for (i = 0; i < MAX_CATEGORIES; i++) {
        if (categories[i].num_items > 0) {
            printf("%s:\n", categories[i].name);
            print_items(categories[i].items, categories[i].num_items);
        }
    }
}

void print_items(ExpenseItem items[], int num_items) {
    int i;

    for (i = 0; i < num_items; i++) {
        printf("%s $%.2f\n", items[i].description, items[i].amount);
    }
}

int main() {
    ExpenseCategory categories[MAX_CATEGORIES];
    ExpenseItem items[MAX_ITEMS];
    int num_categories, num_items;
    char category_name[MAX_NAME_LENGTH];

    read_categories(categories);
    num_categories = 0;

    while (num_categories < MAX_CATEGORIES) {
        printf("Enter name of new category: ");
        scanf("%s", category_name);
        strcpy(categories[num_categories].name, category_name);
        read_items(items, MAX_ITEMS, category_name);
        categories[num_categories].num_items = num_items;
        num_categories++;
    }

    print_categories(categories);

    return 0;
}