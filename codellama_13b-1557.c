//Code Llama-13B DATASET v1.0 Category: Data structures visualization ; Style: all-encompassing
/*
 * A unique C Data structures visualization example program in an all-encompassing style
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structures to represent the different data types
typedef struct {
    char* name;
    int age;
} Person;

typedef struct {
    char* name;
    int year;
    float price;
} Book;

typedef struct {
    int id;
    char* name;
    float weight;
} Product;

// Function to print the data structures
void print_data_structures(Person* people, Book* books, Product* products) {
    printf("People:\n");
    for (int i = 0; i < 3; i++) {
        printf("Name: %s\n", people[i].name);
        printf("Age: %d\n", people[i].age);
        printf("\n");
    }

    printf("Books:\n");
    for (int i = 0; i < 3; i++) {
        printf("Name: %s\n", books[i].name);
        printf("Year: %d\n", books[i].year);
        printf("Price: %f\n", books[i].price);
        printf("\n");
    }

    printf("Products:\n");
    for (int i = 0; i < 3; i++) {
        printf("ID: %d\n", products[i].id);
        printf("Name: %s\n", products[i].name);
        printf("Weight: %f\n", products[i].weight);
        printf("\n");
    }
}

int main() {
    // Initialize the data structures
    Person people[3] = {
        {"John", 25},
        {"Jane", 30},
        {"Bob", 35}
    };

    Book books[3] = {
        {"The C Programming Language", 1972, 39.99},
        {"The GNU C Library", 2019, 19.99},
        {"The Linux Programming Interface", 2017, 59.99}
    };

    Product products[3] = {
        {1, "Computer", 500.00},
        {2, "Keyboard", 10.00},
        {3, "Mouse", 20.00}
    };

    // Print the data structures
    print_data_structures(people, books, products);

    return 0;
}