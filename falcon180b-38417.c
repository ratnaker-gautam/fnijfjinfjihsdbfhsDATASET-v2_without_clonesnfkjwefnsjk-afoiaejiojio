//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 1000
#define MAX_NAME 100
#define MAX_AMOUNT 100
#define MAX_DATE 20

typedef struct {
    char name[MAX_NAME];
    char category[MAX_CATEGORIES];
    char date[MAX_DATE];
    char amount[MAX_AMOUNT];
} item_t;

typedef struct {
    int num_items;
    item_t items[MAX_ITEMS];
} expense_tracker_t;

void init_expense_tracker(expense_tracker_t* et) {
    et->num_items = 0;
}

void add_item(expense_tracker_t* et, char* name, char* category, char* date, char* amount) {
    if (et->num_items >= MAX_ITEMS) {
        printf("Error: cannot add more items\n");
        return;
    }

    item_t* new_item = &et->items[et->num_items];
    strncpy(new_item->name, name, MAX_NAME);
    strncpy(new_item->category, category, MAX_CATEGORIES);
    strncpy(new_item->date, date, MAX_DATE);
    strncpy(new_item->amount, amount, MAX_AMOUNT);

    et->num_items++;
}

void print_item(item_t* item) {
    printf("Name: %s\n", item->name);
    printf("Category: %s\n", item->category);
    printf("Date: %s\n", item->date);
    printf("Amount: $%.2f\n", atof(item->amount));
}

void print_items(expense_tracker_t* et) {
    for (int i = 0; i < et->num_items; i++) {
        print_item(&et->items[i]);
    }
}

int main() {
    expense_tracker_t et;
    init_expense_tracker(&et);

    char input[MAX_NAME + MAX_CATEGORIES + MAX_DATE + MAX_AMOUNT + 2];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char* name = strtok(input, ",");
        char* category = strtok(NULL, ",");
        char* date = strtok(NULL, ",");
        char* amount = strtok(NULL, ",");

        if (name == NULL || category == NULL || date == NULL || amount == NULL) {
            printf("Error: invalid input\n");
            continue;
        }

        add_item(&et, name, category, date, amount);
    }

    print_items(&et);

    return 0;
}