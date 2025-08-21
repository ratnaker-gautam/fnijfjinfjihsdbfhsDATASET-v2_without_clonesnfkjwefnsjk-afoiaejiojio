//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

// Function prototypes
void displayWelcomeMessage();
void displayMenu();
void displayOrder();
void displayShipping();
void displayReceipt();

// Global variables
int orderNumber = 1;
int totalItems = 0;
int totalPrice = 0;

int main() {
    displayWelcomeMessage();
    displayMenu();
    displayOrder();
    displayShipping();
    displayReceipt();
    return 0;
}

void displayWelcomeMessage() {
    printf("Welcome to our Warehouse Management System!\n");
    printf("We are a leading provider of high-quality products.\n");
    printf("What would you like to do today?\n\n");
}

void displayMenu() {
    printf("1. View Products\n");
    printf("2. View Order History\n");
    printf("3. Place Order\n");
    printf("4. Ship Order\n");
    printf("5. Receive Payment\n");
    printf("6. Exit\n");
}

void displayOrder() {
    printf("Order Number: %d\n", orderNumber);
    printf("Total Items: %d\n", totalItems);
    printf("Total Price: %d\n", totalPrice);
    printf("Would you like to add another item to your order? (y/n): ");
    char answer = getchar();
    if (answer == 'y') {
        totalItems++;
        totalPrice += 50;
        displayOrder();
    } else {
        printf("Order placed successfully!\n");
    }
}

void displayShipping() {
    printf("Shipping information:\n");
    printf("Address: 123 Main St.\n");
    printf("City: Anytown\n");
    printf("State: CA\n");
    printf("Zip Code: 12345\n");
    printf("Shipping method: Standard Shipping\n");
    printf("Shipping cost: $10.00\n");
    printf("Total price: %d\n", totalPrice + 10);
}

void displayReceipt() {
    printf("Thank you for shopping with us!\n");
    printf("Your order number is %d\n", orderNumber);
    printf("Total items: %d\n", totalItems);
    printf("Total price: %d\n", totalPrice + 10);
    printf("Shipping method: Standard Shipping\n");
    printf("Shipping cost: $10.00\n");
    printf("Order placed successfully!\n");
}