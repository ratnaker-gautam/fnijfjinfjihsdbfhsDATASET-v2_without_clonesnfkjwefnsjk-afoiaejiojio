//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: Romeo and Juliet
// A tragic tale of love and expenses

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our star-crossed lovers
typedef struct {
    char *name;
    int age;
    double expenses[100];
    int num_expenses;
} Person;

// The Montagues and Capulets
Person romeo = {"Romeo", 16, {}, 0};
Person juliet = {"Juliet", 14, {}, 0};

// A function to add an expense to a person
void add_expense(Person *person, double amount) {
    if (person->num_expenses >= 100) {
        printf("Error: Too many expenses for %s\n", person->name);
        return;
    }
    person->expenses[person->num_expenses++] = amount;
}

// A function to print a person's expenses
void print_expenses(Person person) {
    printf("%s's expenses:\n", person.name);
    for (int i = 0; i < person.num_expenses; i++) {
        printf("  - %.2f\n", person.expenses[i]);
    }
}

// The main function
int main() {
    // Add some expenses to Romeo and Juliet
    add_expense(&romeo, 20.00);
    add_expense(&romeo, 15.00);
    add_expense(&juliet, 10.00);
    add_expense(&juliet, 5.00);

    // Print out their expenses
    print_expenses(romeo);
    print_expenses(juliet);

    // Calculate the total expenses for each person
    double romeo_total = 0.0;
    double juliet_total = 0.0;
    for (int i = 0; i < romeo.num_expenses; i++) {
        romeo_total += romeo.expenses[i];
    }
    for (int i = 0; i < juliet.num_expenses; i++) {
        juliet_total += juliet.expenses[i];
    }

    // Print out the total expenses
    printf("Romeo's total expenses: %.2f\n", romeo_total);
    printf("Juliet's total expenses: %.2f\n", juliet_total);

    // Free the memory allocated for the names
    free(romeo.name);
    free(juliet.name);

    return 0;
}