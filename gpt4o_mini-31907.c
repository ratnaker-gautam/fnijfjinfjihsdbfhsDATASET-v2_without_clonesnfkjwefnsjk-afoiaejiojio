//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    float salary;
} Employee;

typedef struct {
    Employee employees[MAX_RECORDS];
    int count;
} EmployeeDatabase;

void initializeDatabase(EmployeeDatabase *db) {
    db->count = 0;
}

void addEmployee(EmployeeDatabase *db, const char *name, int age, float salary) {
    if (db->count < MAX_RECORDS) {
        strncpy(db->employees[db->count].name, name, MAX_NAME_LEN - 1);
        db->employees[db->count].name[MAX_NAME_LEN - 1] = '\0'; // Ensure null termination
        db->employees[db->count].age = age;
        db->employees[db->count].salary = salary;
        db->count++;
    } else {
        printf("Database is full! Cannot add more employees.\n");
    }
}

void displayEmployees(const EmployeeDatabase *db) {
    printf("Employee List:\n");
    printf("-----------------------------------------------------\n");
    printf("| %-25s | %-3s | %-10s |\n", "Name", "Age", "Salary");
    printf("-----------------------------------------------------\n");
    for (int i = 0; i < db->count; i++) {
        printf("| %-25s | %-3d | $%-9.2f |\n", db->employees[i].name, db->employees[i].age, db->employees[i].salary);
    }
    printf("-----------------------------------------------------\n");
}

void findEmployeeByName(const EmployeeDatabase *db, const char *name) {
    int found = 0;
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->employees[i].name, name) == 0) {
            printf("Found Employee: %s, Age: %d, Salary: $%.2f\n", db->employees[i].name, db->employees[i].age, db->employees[i].salary);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("No employee found with the name %s.\n", name);
    }
}

void sortEmployeesBySalary(EmployeeDatabase *db) {
    for (int i = 0; i < db->count - 1; i++) {
        for (int j = 0; j < db->count - i - 1; j++) {
            if (db->employees[j].salary > db->employees[j + 1].salary) {
                // Swap the employees
                Employee temp = db->employees[j];
                db->employees[j] = db->employees[j + 1];
                db->employees[j + 1] = temp;
            }
        }
    }
}

void freeDatabase(EmployeeDatabase *db) {
    // If dynamic memory is used, free it.
    // Currently, there's no dynamic memory allocation.
}

int main() {
    EmployeeDatabase db;
    initializeDatabase(&db);

    addEmployee(&db, "Alice Johnson", 30, 50000.00);
    addEmployee(&db, "Bob Smith", 28, 55000.00);
    addEmployee(&db, "Charlie Brown", 35, 60000.00);
    addEmployee(&db, "Diana Prince", 29, 52000.00);
    addEmployee(&db, "Ethan Hunt", 40, 70000.00);

    displayEmployees(&db);

    char nameToFind[MAX_NAME_LEN];
    printf("Enter the name of the employee to find: ");
    fgets(nameToFind, MAX_NAME_LEN, stdin);
    nameToFind[strcspn(nameToFind, "\n")] = 0; // Remove newline character
    findEmployeeByName(&db, nameToFind);

    printf("\nSorting employees by salary...\n");
    sortEmployeesBySalary(&db);
    displayEmployees(&db);

    freeDatabase(&db);
    return 0;
}