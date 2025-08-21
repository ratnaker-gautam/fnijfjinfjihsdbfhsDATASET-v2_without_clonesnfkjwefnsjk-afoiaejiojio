//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: configurable
#include <stdio.h>
#include <string.h>

// Define a structure for a product
typedef struct product {
    char name[20];
    int price;
    int quantity;
} product;

// Define a function to calculate the total cost of a product
int calculate_total_cost(product *p) {
    return p->price * p->quantity;
}

// Define a function to display the bill
void display_bill(product *products, int num_products) {
    printf("-------------------------------------------------------------------\n");
    printf("                   Coffee Cafe Billing System\n");
    printf("-------------------------------------------------------------------\n");
    printf("Item\t\t\tPrice\t\t\tQuantity\t\tTotal Cost\n");
    printf("-------------------------------------------------------------------\n");

    for (int i = 0; i < num_products; i++) {
        printf("%s\t\t%d\t\t%d\t\t%d\t\t%d\n", products[i].name, products[i].price, products[i].quantity, calculate_total_cost(&products[i]));
    }

    printf("-------------------------------------------------------------------\n");
    printf("Total Cost: $%d\n", calculate_total_cost(products) );
    printf("-------------------------------------------------------------------\n");
}

// Main function
int main() {
    // Create an array of products
    product products[] = {
        {"Coffee", 5, 10},
        {"Tea", 3, 8},
        {"Juice", 4, 12}
    };

    // Calculate the total cost of all products
    int total_cost = calculate_total_cost(products);

    // Display the bill
    display_bill(products, 3);

    // Print the total cost
    printf("Total Cost: $%d\n", total_cost);

    return 0;
}