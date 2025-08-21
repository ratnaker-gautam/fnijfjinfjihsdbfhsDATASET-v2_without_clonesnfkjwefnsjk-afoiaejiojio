//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: portable
/*
 * Inventory System
 *
 * A portable C program to manage inventory of products.
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>

// Define a struct to represent a product
struct product {
    char name[50];
    int quantity;
    float price;
};

// Define a struct to represent a customer
struct customer {
    char name[50];
    char address[100];
    char phone[20];
};

// Define a struct to represent an order
struct order {
    struct product* products[10];
    int num_products;
    struct customer* customer;
    float total_price;
};

// Function to add a product to an order
void add_product_to_order(struct order* order, struct product* product) {
    order->products[order->num_products] = product;
    order->num_products++;
}

// Function to calculate the total price of an order
float calculate_order_total(struct order* order) {
    float total = 0.0;
    for (int i = 0; i < order->num_products; i++) {
        total += order->products[i]->price;
    }
    return total;
}

// Function to print an order
void print_order(struct order* order) {
    printf("Order Total: %f\n", calculate_order_total(order));
    for (int i = 0; i < order->num_products; i++) {
        printf("Product %d: %s (%d @ %f)\n", i, order->products[i]->name, order->products[i]->quantity, order->products[i]->price);
    }
}

int main() {
    // Create some products
    struct product p1 = { "Apple", 5, 2.50 };
    struct product p2 = { "Banana", 10, 1.50 };
    struct product p3 = { "Orange", 20, 3.00 };

    // Create a customer
    struct customer c1 = { "John Doe", "123 Main St", "555-555-5555" };

    // Create an order
    struct order o1 = { {&p1, &p2, &p3}, 3, &c1, 0.0 };

    // Add products to the order
    add_product_to_order(&o1, &p1);
    add_product_to_order(&o1, &p2);
    add_product_to_order(&o1, &p3);

    // Calculate the total price of the order
    o1.total_price = calculate_order_total(&o1);

    // Print the order
    print_order(&o1);

    return 0;
}