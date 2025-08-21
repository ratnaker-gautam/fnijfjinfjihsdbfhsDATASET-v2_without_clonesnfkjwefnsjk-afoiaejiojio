//Falcon2-11B DATASET v1.0 Category: Personal Finance Planner ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

// Define the structure for the personal finance planner
struct finance_planner {
    char name[50];
    int amount;
    int category;
};

// Function to create a new personal finance planner
struct finance_planner* create_planner() {
    struct finance_planner* planner = (struct finance_planner*) malloc(sizeof(struct finance_planner));
    if (planner == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    return planner;
}

// Function to add a new category to the personal finance planner
void add_category(struct finance_planner* planner, int category) {
    planner->category = category;
}

// Function to add a new amount to the personal finance planner
void add_amount(struct finance_planner* planner, int amount) {
    planner->amount = amount;
}

// Function to print the personal finance planner details
void print_planner(struct finance_planner* planner) {
    printf("Name: %s\n", planner->name);
    printf("Amount: %d\n", planner->amount);
    printf("Category: %d\n", planner->category);
}

// Main function
int main() {
    struct finance_planner* planner = create_planner();
    if (planner == NULL) {
        return 1;
    }

    add_category(planner, 1);
    add_amount(planner, 1000);

    print_planner(planner);

    free(planner);

    return 0;
}