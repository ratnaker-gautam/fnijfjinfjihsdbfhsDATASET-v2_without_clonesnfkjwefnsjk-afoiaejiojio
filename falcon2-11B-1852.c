//Falcon2-11B DATASET v1.0 Category: Cafe Billing System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

int main() {
    // Initialize variables
    int itemCount = 0;
    int totalPrice = 0;
    char itemName[100];
    int itemPrice = 0;
    int quantity = 0;
    
    // Function to calculate total price
    void calculateTotalPrice(int itemCount, int totalPrice, char itemName[], int itemPrice, int quantity) {
        for (int i = 0; i < itemCount; i++) {
            totalPrice += itemPrice * quantity;
        }
    }
    
    // Function to display item name and price
    void displayItemInfo(int itemCount, char itemName[], int itemPrice, int quantity) {
        for (int i = 0; i < itemCount; i++) {
            printf("%s: %d\n", itemName[i], itemPrice);
        }
    }
    
    // Function to prompt user for item name, price, and quantity
    void promptItemInfo() {
        printf("Enter item name: ");
        scanf("%s", itemName);
        printf("Enter item price: ");
        scanf("%d", &itemPrice);
        printf("Enter quantity: ");
        scanf("%d", &quantity);
    }
    
    // Main loop
    while (1) {
        // Prompt user for item name, price, and quantity
        promptItemInfo();
        
        // Add item to list
        itemCount++;
        totalPrice += itemPrice * quantity;
        
        // Display item info
        printf("Item added successfully!\n");
        printf("Item Name: %s\n", itemName);
        printf("Item Price: %d\n", itemPrice);
        printf("Quantity: %d\n", quantity);
        
        // Calculate total price
        calculateTotalPrice(itemCount, totalPrice, itemName, itemPrice, quantity);
        
        // Display total price
        printf("Total Price: %d\n", totalPrice);
        
        // Ask user if they want to add another item
        printf("Do you want to add another item? (y/n): ");
        char choice;
        scanf(" %c", &choice);
        if (choice!= 'y') {
            break;
        }
    }
    
    // Print final total price
    printf("Total Price: %d\n", totalPrice);
    
    // Exit program
    return 0;
}