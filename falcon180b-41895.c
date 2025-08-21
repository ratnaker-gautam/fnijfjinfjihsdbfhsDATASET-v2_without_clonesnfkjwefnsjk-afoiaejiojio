//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 100

// Define the structure for an item
typedef struct {
    char name[MAX_NAME_LEN];
    double price;
    int quantity;
} item_t;

// Function prototypes
int read_items(item_t items[]);
void print_items(item_t items[], int num_items);
double get_total_cost(item_t items[], int num_items);

int main() {
    item_t items[MAX_ITEMS];
    int num_items;

    // Read in the items
    num_items = read_items(items);

    // Print the items
    printf("Items:\n");
    print_items(items, num_items);

    // Calculate the total cost
    double total_cost = get_total_cost(items, num_items);
    printf("Total cost: $%.2f\n", total_cost);

    return 0;
}

// Reads in the items from the user
int read_items(item_t items[]) {
    int num_items = 0;
    char input[MAX_NAME_LEN];

    while (num_items < MAX_ITEMS && fgets(input, MAX_NAME_LEN, stdin)!= NULL) {
        item_t item;
        sscanf(input, "%s $%.2f %d", item.name, &item.price, &item.quantity);
        items[num_items++] = item;
    }

    return num_items;
}

// Prints the items to the console
void print_items(item_t items[], int num_items) {
    for (int i = 0; i < num_items; i++) {
        printf("%s $%.2f %d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

// Calculates the total cost of the items
double get_total_cost(item_t items[], int num_items) {
    double total_cost = 0.0;

    for (int i = 0; i < num_items; i++) {
        total_cost += items[i].price * items[i].quantity;
    }

    return total_cost;
}