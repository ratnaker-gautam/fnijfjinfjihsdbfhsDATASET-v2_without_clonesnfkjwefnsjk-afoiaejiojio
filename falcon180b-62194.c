//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LEN 20
#define MAX_DESC_LEN 50
#define MAX_QUANTITY 100
#define MAX_PRICE 1000

// Struct for an item in the database
typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESC_LEN];
    int quantity;
    int price;
} Item;

// Function to add an item to the database
void addItem(Item *database, int numItems, char *name, char *description, int quantity, int price) {
    if (numItems >= MAX_ITEMS) {
        printf("Error: Database is full.\n");
        return;
    }

    strncpy(database[numItems].name, name, MAX_NAME_LEN);
    strncpy(database[numItems].description, description, MAX_DESC_LEN);
    database[numItems].quantity = quantity;
    database[numItems].price = price;

    numItems++;
}

// Function to search for an item in the database
int searchItem(Item *database, int numItems, char *name) {
    for (int i = 0; i < numItems; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

// Function to print the database
void printDatabase(Item *database, int numItems) {
    printf("Item\tName\tDescription\tQuantity\tPrice\n");

    for (int i = 0; i < numItems; i++) {
        printf("%d\t%s\t%s\t%d\t%d\n", i+1, database[i].name, database[i].description, database[i].quantity, database[i].price);
    }
}

// Main function
int main() {
    Item database[MAX_ITEMS];
    int numItems = 0;

    // Add some items to the database
    addItem(database, numItems, "Water", "Clean drinking water", 10, 50);
    addItem(database, numItems, "Food", "Non-perishable food item", 5, 100);
    addItem(database, numItems, "Ammo", "Bullets for your gun", 20, 200);

    // Print the database
    printDatabase(database, numItems);

    // Search for an item
    int index = searchItem(database, numItems, "Water");

    if (index!= -1) {
        printf("Found item: %s\n", database[index].name);
    } else {
        printf("Item not found.\n");
    }

    return 0;
}