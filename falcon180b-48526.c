//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the structure for a product
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

// Define the structure for an order
typedef struct {
    int orderID;
    char customerName[50];
    Product products[10];
    int numProducts;
} Order;

// Function to generate a random product
Product generateProduct() {
    Product p;
    strcpy(p.name, "Random Product");
    p.quantity = rand() % 100;
    p.price = (float)rand() / RAND_MAX;
    return p;
}

// Function to generate a random order
Order generateOrder() {
    Order o;
    o.orderID = rand();
    strcpy(o.customerName, "Random Customer");
    o.numProducts = rand() % 10;
    for (int i = 0; i < o.numProducts; i++) {
        o.products[i] = generateProduct();
    }
    return o;
}

// Function to print an order
void printOrder(Order o) {
    printf("Order ID: %d\n", o.orderID);
    printf("Customer Name: %s\n", o.customerName);
    printf("Products:\n");
    for (int i = 0; i < o.numProducts; i++) {
        printf("Name: %s\n", o.products[i].name);
        printf("Quantity: %d\n", o.products[i].quantity);
        printf("Price: $%.2f\n", o.products[i].price);
        printf("\n");
    }
}

// Function to calculate the total price of an order
float calculateTotalPrice(Order o) {
    float totalPrice = 0;
    for (int i = 0; i < o.numProducts; i++) {
        totalPrice += o.products[i].quantity * o.products[i].price;
    }
    return totalPrice;
}

// Function to place an order
void placeOrder(Order o) {
    printf("Placing order for %s...\n", o.customerName);
    float totalPrice = calculateTotalPrice(o);
    printf("Total price: $%.2f\n", totalPrice);
    printf("Order placed successfully!\n");
}

int main() {
    srand(time(NULL));

    // Place 10 random orders
    for (int i = 0; i < 10; i++) {
        Order o = generateOrder();
        printOrder(o);
        placeOrder(o);
    }

    return 0;
}