//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int quantity;
} Fruit;

typedef struct {
    Fruit fruits[MAX_ENTRIES];
    int count;
} HappyDatabase;

// Function to initialize HappyDatabase
void initializeDatabase(HappyDatabase *db) {
    db->count = 0;
}

// Function to add fruit to the database
void addFruit(HappyDatabase *db, const char *name, int quantity) {
    if (db->count < MAX_ENTRIES) {
        strcpy(db->fruits[db->count].name, name);
        db->fruits[db->count].quantity = quantity;
        db->count++;
        printf("Yay! Added %s with quantity %d to the database!\n", name, quantity);
    } else {
        printf("Oops! The database is full! Can't add more fruits!\n");
    }
}

// Function to search for a fruit in the database
void searchFruit(HappyDatabase *db, const char *name) {
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->fruits[i].name, name) == 0) {
            printf("Found! %s has a quantity of %d. Keep enjoying the fruits!\n", name, db->fruits[i].quantity);
            return;
        }
    }
    printf("Oh no! %s is not in the Happy Database! Let's add it!\n", name);
}

// Function to display all fruits in the database
void displayFruits(HappyDatabase *db) {
    if (db->count == 0) {
        printf("The Happy Database is empty! Let's fill it with joy!\n");
        return;
    }
    printf("Here are the delicious fruits in the Happy Database:\n");
    for (int i = 0; i < db->count; i++) {
        printf(" - %s : %d\n", db->fruits[i].name, db->fruits[i].quantity);
    }
}

// Main function
int main() {
    HappyDatabase myDatabase;
    initializeDatabase(&myDatabase);
    
    // Adding some fruits
    addFruit(&myDatabase, "Apple", 10);
    addFruit(&myDatabase, "Banana", 20);
    addFruit(&myDatabase, "Cherry", 15);
    
    // Displaying fruits
    displayFruits(&myDatabase);
    
    // Searching for fruits
    searchFruit(&myDatabase, "Apple");
    searchFruit(&myDatabase, "Grapes"); // not in the database
    
    // Add more fruits
    addFruit(&myDatabase, "Grapes", 25);
    displayFruits(&myDatabase);
    
    // Searching again for grapes
    searchFruit(&myDatabase, "Grapes");
   
    // End the program in a happy way
    printf("Thank you for using the Happy Database! Keep spreading joy with fruits!\n");
    
    return 0;
}