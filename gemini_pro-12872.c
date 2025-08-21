//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Sherlock's medical store
typedef struct {
    char name[50];
    int quantity;
    float price;
} medicine;

// Array of medicines
medicine stock[100];

// Number of medicines in stock
int stock_count = 0;

// Function to add a medicine to the stock
void add_medicine(char *name, int quantity, float price) {
    strcpy(stock[stock_count].name, name);
    stock[stock_count].quantity = quantity;
    stock[stock_count].price = price;
    stock_count++;
}

// Function to remove a medicine from the stock
void remove_medicine(char *name) {
    int i;
    for (i = 0; i < stock_count; i++) {
        if (strcmp(stock[i].name, name) == 0) {
            stock_count--;
            for (; i < stock_count; i++) {
                strcpy(stock[i].name, stock[i + 1].name);
                stock[i].quantity = stock[i + 1].quantity;
                stock[i].price = stock[i + 1].price;
            }
            break;
        }
    }
}

// Function to find a medicine in the stock
medicine *find_medicine(char *name) {
    int i;
    for (i = 0; i < stock_count; i++) {
        if (strcmp(stock[i].name, name) == 0) {
            return &stock[i];
        }
    }
    return NULL;
}

// Function to print the stock
void print_stock() {
    int i;
    printf("Sherlock's Medical Store\n");
    printf("=======================\n");
    for (i = 0; i < stock_count; i++) {
        printf("%s\t%d\t%.2f\n", stock[i].name, stock[i].quantity, stock[i].price);
    }
}

// Main function
int main() {
    // Add some medicines to the stock
    add_medicine("Aspirin", 100, 10.0);
    add_medicine("Ibuprofen", 50, 5.0);
    add_medicine("Paracetamol", 200, 20.0);

    // Print the stock
    print_stock();

    // Remove a medicine from the stock
    remove_medicine("Ibuprofen");

    // Find a medicine in the stock
    medicine *med = find_medicine("Paracetamol");
    if (med != NULL) {
        printf("Found %s in stock.\n", med->name);
    } else {
        printf("Medicine not found.\n");
    }

    // Print the stock again
    print_stock();

    return 0;
}