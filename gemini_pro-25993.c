//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: genius
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char name[256];
    int age;
} Person;

typedef struct {
    int id;
    char name[256];
    int num_employees;
    Person employees[10];
} Company;

int main() {
    // Create a database of companies
    Company companies[10];

    // Initialize the companies
    for (int i = 0; i < 10; i++) {
        companies[i].id = i;
        sprintf(companies[i].name, "Company %d", i);
        companies[i].num_employees = 0;
    }

    // Add some employees to the companies
    Person employees[10] = {
        {1, "John Smith", 30},
        {2, "Jane Doe", 25},
        {3, "Bob Johnson", 40},
        {4, "Alice White", 35},
        {5, "Tom Brown", 28},
        {6, "Mary Green", 32},
        {7, "David Wilson", 29},
        {8, "Susan Davis", 31},
        {9, "Mark Miller", 41},
        {10, "Linda Rodriguez", 33}
    };

    for (int i = 0; i < 10; i++) {
        int company_id = rand() % 10;
        companies[company_id].employees[companies[company_id].num_employees++] = employees[i];
    }

    // Print the database of companies
    for (int i = 0; i < 10; i++) {
        printf("Company %d: %s\n", companies[i].id, companies[i].name);
        printf("Employees:\n");
        for (int j = 0; j < companies[i].num_employees; j++) {
            printf("  - %s (%d)\n", companies[i].employees[j].name, companies[i].employees[j].age);
        }
    }

    return 0;
}