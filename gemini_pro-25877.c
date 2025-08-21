//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// I'm the warehouse manager, and I'm here to help!
typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

// Our warehouse is a bit of a mess, so we'll use a linked list to keep track of everything.
typedef struct Node {
    Item item;
    struct Node *next;
} Node;

// And here's the head of our linked list.
Node *head = NULL;

// Oh no! A customer has just placed a huge order.
int processOrder(char *order) {
    // First, we need to parse the order.
    char *itemNames[100];
    int itemQuantities[100];
    int numItems = 0;
    char *pch = strtok(order, " ");
    while (pch != NULL) {
        itemNames[numItems] = pch;
        pch = strtok(NULL, " ");
        numItems++;
    }

    // Now, we need to check if we have enough of each item in stock.
    for (int i = 0; i < numItems; i++) {
        // Find the item in our warehouse.
        Node *current = head;
        while (current != NULL && strcmp(current->item.name, itemNames[i]) != 0) {
            current = current->next;
        }

        // If we don't have enough of the item in stock, we're in trouble!
        if (current == NULL || current->item.quantity < itemQuantities[i]) {
            return 0;
        }
    }

    // If we have enough of each item in stock, we can fulfill the order.
    for (int i = 0; i < numItems; i++) {
        // Find the item in our warehouse.
        Node *current = head;
        while (current != NULL && strcmp(current->item.name, itemNames[i]) != 0) {
            current = current->next;
        }

        // Reduce the quantity of the item in stock.
        current->item.quantity -= itemQuantities[i];
    }

    return 1;
}

// A new shipment has just arrived!
int receiveShipment(char *shipment) {
    // First, we need to parse the shipment.
    char *itemNames[100];
    int itemQuantities[100];
    int numItems = 0;
    char *pch = strtok(shipment, " ");
    while (pch != NULL) {
        itemNames[numItems] = pch;
        pch = strtok(NULL, " ");
        numItems++;
    }

    // Now, we need to add each item to our warehouse.
    for (int i = 0; i < numItems; i++) {
        // Find the item in our warehouse.
        Node *current = head;
        while (current != NULL && strcmp(current->item.name, itemNames[i]) != 0) {
            current = current->next;
        }

        // If the item is already in our warehouse, we just need to increase its quantity.
        if (current != NULL) {
            current->item.quantity += itemQuantities[i];
        }
        // Otherwise, we need to add a new item to our warehouse.
        else {
            Node *newNode = malloc(sizeof(Node));
            strcpy(newNode->item.name, itemNames[i]);
            newNode->item.quantity = itemQuantities[i];
            newNode->next = head;
            head = newNode;
        }
    }

    return 1;
}

// I'm getting a bit old, and I need to take a break.
int main() {
    // Let's process a few orders.
    processOrder("10 apples 5 oranges");
    processOrder("20 bananas 10 grapes");
    processOrder("30 tomatoes 15 potatoes");

    // And let's receive a few shipments.
    receiveShipment("50 apples 25 oranges");
    receiveShipment("30 bananas 10 grapes");
    receiveShipment("40 tomatoes 20 potatoes");

    // Now, let's see what's in our warehouse.
    Node *current = head;
    while (current != NULL) {
        printf("%s: %d\n", current->item.name, current->item.quantity);
        current = current->next;
    }

    return 0;
}