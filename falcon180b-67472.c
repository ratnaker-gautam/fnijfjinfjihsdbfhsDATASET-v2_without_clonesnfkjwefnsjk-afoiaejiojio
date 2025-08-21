//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    double cost;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
} ShoppingList;

void InitializeShoppingList(ShoppingList* list) {
    list->num_items = 0;
}

void AddItem(ShoppingList* list, Item item) {
    if (list->num_items >= MAX_ITEMS) {
        printf("Error: Shopping list is full.\n");
        return;
    }
    list->items[list->num_items++] = item;
}

void PrintShoppingList(ShoppingList* list) {
    if (list->num_items == 0) {
        printf("Shopping list is empty.\n");
        return;
    }
    printf("Shopping list:\n");
    for (int i = 0; i < list->num_items; i++) {
        printf("%d. %s - $%.2f\n", i+1, list->items[i].name, list->items[i].cost);
    }
}

void CalculateTotalCost(ShoppingList* list, double* total_cost) {
    *total_cost = 0.0;
    for (int i = 0; i < list->num_items; i++) {
        *total_cost += list->items[i].cost;
    }
}

int main() {
    ShoppingList shopping_list;
    InitializeShoppingList(&shopping_list);

    AddItem(&shopping_list, (Item){"Apples", "Fresh and juicy", 1.99});
    AddItem(&shopping_list, (Item){"Bananas", "Yellow and sweet", 0.99});
    AddItem(&shopping_list, (Item){"Oranges", "Citrusy and refreshing", 2.49});

    PrintShoppingList(&shopping_list);

    double total_cost;
    CalculateTotalCost(&shopping_list, &total_cost);
    printf("Total cost: $%.2f\n", total_cost);

    return 0;
}