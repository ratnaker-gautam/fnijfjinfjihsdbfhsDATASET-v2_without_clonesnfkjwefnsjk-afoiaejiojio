//Falcon2-11B DATASET v1.0 Category: Database Indexing System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent an item in the database
typedef struct {
    char name[100];
    int price;
} Item;

// Structure to represent the database
typedef struct {
    Item items[100];
    int count;
} Database;

// Function to initialize the database
void initDB(Database* db) {
    db->count = 0;
}

// Function to add an item to the database
void addItem(Database* db, char* name, int price) {
    Item newItem;
    strcpy(newItem.name, name);
    newItem.price = price;
    db->items[db->count] = newItem;
    db->count++;
}

// Function to search for an item in the database
int searchItem(Database* db, char* name) {
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->items[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to print the database
void printDB(Database* db) {
    printf("Database:\n");
    for (int i = 0; i < db->count; i++) {
        printf("Item %d: %s, Price: %d\n", i+1, db->items[i].name, db->items[i].price);
    }
}

// Main function
int main() {
    Database db;
    initDB(&db);
    addItem(&db, "Apple", 1);
    addItem(&db, "Banana", 0.5);
    addItem(&db, "Orange", 0.3);
    printDB(&db);
    printf("Search for Apple: %d\n", searchItem(&db, "Apple"));
    printf("Search for Carrot: %d\n", searchItem(&db, "Carrot"));
    return 0;
}