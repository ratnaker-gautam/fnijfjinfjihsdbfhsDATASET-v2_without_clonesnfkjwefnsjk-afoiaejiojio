//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

// Struct to hold item information
typedef struct {
    char name[MAX_NAME_LENGTH];
    char amount[MAX_AMOUNT_LENGTH];
} item_t;

// Function to compare two items by name
int compare_items(const void *a, const void *b) {
    const item_t *item1 = a;
    const item_t *item2 = b;
    return strcmp(item1->name, item2->name);
}

// Function to add an item to the list
void add_item(item_t *items, int num_items, char *name, char *amount) {
    strncpy(items[num_items].name, name, MAX_NAME_LENGTH);
    strncpy(items[num_items].amount, amount, MAX_AMOUNT_LENGTH);
    num_items++;
}

// Function to display the item list
void display_items(item_t *items, int num_items) {
    printf("Name\tAmount\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s\t%s\n", items[i].name, items[i].amount);
    }
}

// Function to calculate the total amount
double calculate_total(item_t *items, int num_items) {
    double total = 0;
    for (int i = 0; i < num_items; i++) {
        total += atof(items[i].amount);
    }
    return total;
}

// Function to sort the item list by name
void sort_items(item_t *items, int num_items) {
    qsort(items, num_items, sizeof(item_t), compare_items);
}

// Main function
int main() {
    item_t items[MAX_ITEMS];
    int num_items = 0;
    char name[MAX_NAME_LENGTH];
    char amount[MAX_AMOUNT_LENGTH];

    // Add some items
    add_item(items, num_items, "Salary", "2000");
    add_item(items, num_items, "Rent", "800");
    add_item(items, num_items, "Groceries", "300");
    add_item(items, num_items, "Entertainment", "100");

    // Display the item list
    printf("Item List:\n");
    display_items(items, num_items);

    // Calculate the total amount
    double total = calculate_total(items, num_items);
    printf("Total Amount: $%.2f\n", total);

    // Sort the item list by name
    sort_items(items, num_items);

    // Display the sorted item list
    printf("Sorted Item List:\n");
    display_items(items, num_items);

    return 0;
}