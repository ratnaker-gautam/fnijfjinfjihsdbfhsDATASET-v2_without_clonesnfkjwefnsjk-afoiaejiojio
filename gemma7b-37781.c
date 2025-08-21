//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEM_NUM 10

typedef struct Item {
    char name[20];
    int price;
    int quantity;
} Item;

Item items[MAX_ITEM_NUM] = {
    {"Coffee", 50, 0},
    {"Tea", 40, 0},
    {"Juice", 30, 0},
    {"Smoothie", 60, 0},
    {"Biscuits", 20, 0},
    {"Cookies", 15, 0},
    {"Cake", 35, 0},
    {"Pizza", 45, 0},
    {"Sandwiches", 25, 0},
    {"Wraps", 32, 0}
};

int main() {
    int item_num = 0;
    char order[200];
    float total_price = 0;

    printf("Welcome to the C Cafe!\n");

    // Get the customer's order
    printf("Please enter your order: ");
    fgets(order, 200, stdin);

    // Parse the customer's order
    char *item_name = strtok(order, ",");

    // Iterate over the items in the menu
    while (item_name) {
        int found = 0;

        for (int i = 0; i < MAX_ITEM_NUM; i++) {
            if (strcmp(item_name, items[i].name) == 0) {
                found = 1;
                items[i].quantity++;
            }
        }

        if (!found) {
            printf("Error: item not found.\n");
        }

        item_name = strtok(NULL, ",");
    }

    // Calculate the total price
    for (int i = 0; i < MAX_ITEM_NUM; i++) {
        total_price += items[i].price * items[i].quantity;
    }

    // Print the total price
    printf("Total price: %.2f\n", total_price);

    return 0;
}