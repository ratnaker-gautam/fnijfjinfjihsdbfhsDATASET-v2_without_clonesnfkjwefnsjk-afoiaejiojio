//Falcon-180B DATASET v1.0 Category: Data mining ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items that can be stored in the dataset
#define MAX_ITEMS 1000

// Define the structure of each item in the dataset
typedef struct {
    int id;
    char name[50];
    int price;
} Item;

// Declare the dataset
Item dataset[MAX_ITEMS];

// Declare the number of items in the dataset
int num_items = 0;

// Function to add an item to the dataset
void add_item(int id, char* name, int price) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: dataset is full\n");
        return;
    }
    dataset[num_items].id = id;
    strcpy(dataset[num_items].name, name);
    dataset[num_items].price = price;
    num_items++;
}

// Function to search for an item in the dataset by ID
int search_item(int id) {
    for (int i = 0; i < num_items; i++) {
        if (dataset[i].id == id) {
            return i;
        }
    }
    return -1; // item not found
}

// Function to sort the dataset by price
void sort_dataset() {
    for (int i = 0; i < num_items - 1; i++) {
        for (int j = i + 1; j < num_items; j++) {
            if (dataset[j].price < dataset[i].price) {
                Item temp = dataset[i];
                dataset[i] = dataset[j];
                dataset[j] = temp;
            }
        }
    }
}

// Function to print the dataset
void print_dataset() {
    printf("ID\tName\tPrice\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d\t%s\t%d\n", dataset[i].id, dataset[i].name, dataset[i].price);
    }
}

int main() {
    // Add some items to the dataset
    add_item(1, "Apple", 100);
    add_item(2, "Banana", 200);
    add_item(3, "Cherry", 300);
    add_item(4, "Durian", 400);

    // Print the dataset
    print_dataset();

    // Sort the dataset by price
    sort_dataset();

    // Print the sorted dataset
    print_dataset();

    return 0;
}