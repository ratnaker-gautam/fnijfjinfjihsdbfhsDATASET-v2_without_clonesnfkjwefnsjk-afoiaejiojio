//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the structure of a product
typedef struct product {
    char name[50];
    float price;
    int quantity;
} product;

// Define the function to calculate the total cost of a product
float calculate_total_cost(product *p) {
    return p->price * p->quantity;
}

// Define the function to display the bill
void display_bill(product *products, int num_products) {
    printf("----------------------------------------------------------------\n");
    printf("                   Coffee Cafe Billing System\n");
    printf("----------------------------------------------------------------\n");
    printf("Item\t\t\t\tPrice\t\t\tQuantity\t\tTotal Cost\n");
    printf("----------------------------------------------------------------\n");

    for (int i = 0; i < num_products; i++) {
        printf("%s\t\t\t%.2f\t\t%d\t\t%.2f\n", products[i].name, products[i].price, products[i].quantity, calculate_total_cost(&products[i]));
    }

    printf("----------------------------------------------------------------\n");
    printf("Total Cost: %.2f\n", calculate_total_cost(products) );
    printf("----------------------------------------------------------------\n");
    printf("Thank you for your visit to Coffee Cafe!\n");
    printf("----------------------------------------------------------------\n");
}

int main() {
    // Create an array of products
    product products[] = {
        {"Cappuccino", 5.0, 2},
        {"Latte", 4.0, 1},
        {"Americano", 3.0, 3},
        {"Coffee", 2.0, 4}
    };

    // Calculate the total cost of the products
    float total_cost = calculate_total_cost(products);

    // Display the bill
    display_bill(products, 4);

    return 0;
}