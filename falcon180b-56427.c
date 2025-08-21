//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000

// Define the structure of the database
typedef struct {
    char name[50];
    int age;
    float salary;
} Employee;

// Function to insert a new employee
void insert_employee(Employee *db, int count, char *name, int age, float salary) {
    if (count >= MAX_ENTRIES) {
        printf("Database is full\n");
        return;
    }

    strcpy(db[count].name, name);
    db[count].age = age;
    db[count].salary = salary;
    count++;
}

// Function to search for an employee
int search_employee(Employee *db, int count, char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(db[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to print all employees
void print_employees(Employee *db, int count) {
    printf("Name\tAge\tSalary\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%d\t%.2f\n", db[i].name, db[i].age, db[i].salary);
    }
}

int main() {
    Employee db[MAX_ENTRIES];
    int count = 0;

    // Initialize the database with some employees
    insert_employee(db, count, "John Doe", 30, 50000);
    insert_employee(db, count, "Jane Smith", 25, 45000);
    insert_employee(db, count, "Bob Johnson", 35, 60000);

    // Print all employees
    print_employees(db, count);

    // Search for an employee
    int index = search_employee(db, count, "Jane Smith");
    if (index!= -1) {
        printf("Employee found at index %d\n", index);
    } else {
        printf("Employee not found\n");
    }

    return 0;
}