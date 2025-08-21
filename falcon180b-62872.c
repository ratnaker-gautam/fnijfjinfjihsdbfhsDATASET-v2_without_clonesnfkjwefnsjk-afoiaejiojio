//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_EXPENSE_CATEGORIES 100

typedef struct {
    char name[MAX_LINE_LENGTH];
    double amount;
} expense;

typedef struct {
    char name[MAX_LINE_LENGTH];
    int count;
    double total;
} expense_category;

expense_category categories[MAX_EXPENSE_CATEGORIES];
int num_categories = 0;

void add_category(char* name) {
    if (num_categories >= MAX_EXPENSE_CATEGORIES) {
        printf("Error: Too many expense categories.\n");
        return;
    }
    strcpy(categories[num_categories].name, name);
    categories[num_categories].count = 0;
    categories[num_categories].total = 0.0;
    num_categories++;
}

int get_category_index(char* name) {
    int i;
    for (i = 0; i < num_categories; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_expense(char* name, double amount) {
    int category_index = get_category_index(name);
    if (category_index == -1) {
        printf("Error: Expense category not found.\n");
        return;
    }
    categories[category_index].count++;
    categories[category_index].total += amount;
}

void print_categories() {
    printf("Expense Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s:\n", categories[i].name);
        printf("  Count: %d\n", categories[i].count);
        printf("  Total: $%.2f\n", categories[i].total);
        printf("\n");
    }
}

int main() {
    char input_buffer[MAX_LINE_LENGTH];
    char* input_position = input_buffer;
    char* token;
    char* name;
    double amount;

    add_category("Romantic Dinners");
    add_category("Flowers");
    add_category("Gifts");

    while (fgets(input_buffer, MAX_LINE_LENGTH, stdin)!= NULL) {
        input_position = input_buffer;
        token = strtok(input_position, ",");
        name = strtok(NULL, ",");
        amount = strtod(name, NULL);
        add_expense(token, amount);
        input_position = NULL;
    }

    print_categories();

    return 0;
}