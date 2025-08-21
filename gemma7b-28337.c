//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: artistic
#include <stdio.h>
#include <string.h>

// Define the number of items in the store
#define NUM_ITEMS 10

// Define an item structure
typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

// Create an array of items
Item items[NUM_ITEMS] = {
    {"Paracetamol", 100, 2.0},
    {"Ibuprofen", 80, 2.5},
    {"Acetaminophen", 60, 3.0},
    {"Aspirin", 40, 2.2},
    {"Cough Syrup", 20, 4.0},
    {"Fluids", 150, 1.5},
    {"Bandages", 120, 1.2},
    {"Creams", 80, 1.8},
    {"Ointments", 60, 1.9},
    {"First Aid Kit", 40, 3.5}
};

// Function to find an item
Item* findItem(char* name) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return &items[i];
        }
    }
    return NULL;
}

// Function to update an item's quantity
void updateItemQuantity(char* name, int quantity) {
    Item* item = findItem(name);
    if (item) {
        item->quantity = quantity;
    }
}

// Function to display all items
void displayItems() {
    for (int i = 0; i < NUM_ITEMS; i++) {
        printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    // Update the quantity of Ibuprofen to 90
    updateItemQuantity("Ibuprofen", 90);

    // Display all items
    displayItems();

    return 0;
}