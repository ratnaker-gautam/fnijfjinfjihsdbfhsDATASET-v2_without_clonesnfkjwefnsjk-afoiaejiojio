//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Menu structure definition
typedef struct {
    char name[20];
    float price;
} MenuItem;

// Node structure definition for order linked list
typedef struct Node {
    MenuItem item;
    int quantity;
    struct Node* next;
} Node;

// Global variables
MenuItem menu[] = {{"Coffee", 1.5}, {"Tea", 1.0}, {"Cake", 2.5}, {"Sandwich", 3.5}};
Node* head = NULL;

// Function to add an item to the order list
void addToOrder(MenuItem item, int quantity) {
    Node* newNode = (Node*) malloc(sizeof(Node));
    newNode->item = item;
    newNode->quantity = quantity;
    newNode->next = head;
    head = newNode;
}

// Function to calculate total cost of the order
float calculateTotal() {
    Node* current = head;
    float total = 0.0;
    while (current != NULL) {
        total += current->item.price * current->quantity;
        current = current->next;
    }
    return total;
}

// Function to display the menu
void displayMenu() {
    int i;
    for (i = 0; i < 4; i++) {
        printf("%s - %.2f\n", menu[i].name, menu[i].price);
    }
}

// Function to take user input for order
void takeOrder() {
    int choice, quantity;
    MenuItem item;

    printf("Enter the item number from the menu: ");
    scanf("%d", &choice);

    printf("Enter the quantity: ");
    scanf("%d", &quantity);

    item.price = menu[choice - 1].price;
    strcpy(item.name, menu[choice - 1].name);

    addToOrder(item, quantity);
}

// Main function
int main() {
    int choice;

    while (1) {
        displayMenu();
        printf("Enter 0 to place order or 5 to checkout:\n");
        scanf("%d", &choice);

        if (choice == 0) {
            takeOrder();
        } else if (choice == 5) {
            printf("Total cost of your order: %.2f\n", calculateTotal());
            head = NULL; // Clear order list for next customer
            break;
        }
    }

    return 0;
}