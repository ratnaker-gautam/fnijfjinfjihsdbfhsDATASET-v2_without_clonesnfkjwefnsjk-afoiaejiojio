//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define maximum number of items that can be ordered
#define MAX_ITEMS 10

// Define structure for an item in the menu
typedef struct {
    char name[50];
    float price;
} Item;

// Function to display the menu
void displayMenu(Item menu[], int numItems) {
    printf("Welcome to the Cafe!\n");
    printf("Here's what we have on the menu:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%d. %s - $%.2f\n", i+1, menu[i].name, menu[i].price);
    }
    printf("\n");
}

// Function to take the customer's order
void takeOrder(Item menu[], int numItems, char order[MAX_ITEMS][50], int *numOrdered) {
    printf("What would you like to order?\n");
    char input[100];
    int i = 0;
    while (i < MAX_ITEMS && *numOrdered < numItems) {
        printf("Order #%d: ", *numOrdered+1);
        scanf("%s", input);
        strcpy(order[*numOrdered], input);
        i++;
        (*numOrdered)++;
    }
}

// Function to calculate the total cost of the order
float calculateTotal(Item menu[], int numItems, char order[MAX_ITEMS][50], int numOrdered) {
    float total = 0.0;
    for (int i = 0; i < numOrdered; i++) {
        for (int j = 0; j < numItems; j++) {
            if (strcmp(order[i], menu[j].name) == 0) {
                total += menu[j].price;
                break;
            }
        }
    }
    return total;
}

// Function to print the receipt
void printReceipt(float total) {
    printf("\nThank you for your order!\n");
    printf("Your total comes to $%.2f.\n", total);
    printf("Have a great day!\n\n");
}

int main() {
    // Define the menu
    Item menu[MAX_ITEMS] = {{"Coffee", 2.50}, {"Tea", 1.75}, {"Soda", 1.25}, {"Juice", 2.00}, {"Pastry", 1.50}, {"Sandwich", 4.25}, {"Salad", 3.50}, {"Chips", 1.00}, {"Candy", 0.75}, {"Ice Cream", 2.50}};
    int numItems = sizeof(menu)/sizeof(menu[0]);

    // Initialize the order array
    char order[MAX_ITEMS][50];
    int numOrdered = 0;

    // Display the menu
    displayMenu(menu, numItems);

    // Take the customer's order
    takeOrder(menu, numItems, order, &numOrdered);

    // Calculate the total cost of the order
    float total = calculateTotal(menu, numItems, order, numOrdered);

    // Print the receipt
    printReceipt(total);

    return 0;
}