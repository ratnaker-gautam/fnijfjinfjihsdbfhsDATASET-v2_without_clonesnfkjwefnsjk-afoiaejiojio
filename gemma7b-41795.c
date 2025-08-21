//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: creative
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store item information
typedef struct item {
    char name[20];
    int price;
    int quantity;
} item_t;

// Define a function to calculate the total cost
int calculate_total_cost(item_t *items, int num_items) {
    int total_cost = 0;
    for (int i = 0; i < num_items; i++) {
        total_cost += items[i].price * items[i].quantity;
    }
    return total_cost;
}

// Define a function to print the bill
void print_bill(item_t *items, int num_items, int total_cost) {
    printf("----------------------------------------------------------------\n");
    printf("                                 C Cafe Bill\n");
    printf("----------------------------------------------------------------\n");
    printf("Item\t\tPrice\t\tQuantity\t\tTotal Cost\n");
    printf("----------------------------------------------------------------\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s\t\t%d\t\t%d\t\t%d\n", items[i].name, items[i].price, items[i].quantity, items[i].price * items[i].quantity);
    }
    printf("----------------------------------------------------------------\n");
    printf("Total Cost:\t\t\t\t\t%d\n", total_cost);
    printf("----------------------------------------------------------------\n");
    printf("Thank you for your visit to C Cafe!\n");
    printf("----------------------------------------------------------------\n");
}

int main() {
    // Create an array of items
    item_t items[] = {
        {"Coffee", 50, 2},
        {"Tea", 30, 1},
        {"Juice", 20, 3}
    };

    // Calculate the total cost
    int total_cost = calculate_total_cost(items, 3);

    // Print the bill
    print_bill(items, 3, total_cost);

    return 0;
}