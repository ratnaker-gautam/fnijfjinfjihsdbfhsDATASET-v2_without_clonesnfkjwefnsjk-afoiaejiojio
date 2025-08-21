//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Define the structure of a product
typedef struct product {
    char name[50];
    int quantity;
    float price;
} product;

// Define the function to calculate the total cost of an order
float calculate_total_cost(product *products, int num_products) {
    float total_cost = 0;
    for (int i = 0; i < num_products; i++) {
        total_cost += products[i].quantity * products[i].price;
    }
    return total_cost;
}

// Define the function to print the bill
void print_bill(product *products, int num_products, float total_cost) {
    printf("-----------------------------------------------------------------------\n");
    printf("C Cafe Billing System\n");
    printf("-----------------------------------------------------------------------\n");
    printf("Order Details:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%s: %d @ %.2f = %.2f\n", products[i].name, products[i].quantity, products[i].price, products[i].quantity * products[i].price);
    }
    printf("Total Cost: %.2f\n", total_cost);
    printf("-----------------------------------------------------------------------\n");
    printf("Thank you for your visit to C Cafe!\n");
    printf("-----------------------------------------------------------------------\n");
}

int main() {
    // Create an array of products
    product products[] = {
        {"Coffee", 2, 5.0},
        {"Tea", 1, 3.0},
        {"Juice", 0, 2.0},
        {"Soda", 3, 4.0}
    };

    // Calculate the total cost of the order
    float total_cost = calculate_total_cost(products, 4);

    // Print the bill
    print_bill(products, 4, total_cost);

    return 0;
}