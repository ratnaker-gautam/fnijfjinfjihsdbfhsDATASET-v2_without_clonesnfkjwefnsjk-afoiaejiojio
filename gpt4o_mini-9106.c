//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LENGTH 100

// Define the structure for an employee node
typedef struct Employee {
    char name[NAME_LENGTH];
    struct Employee* manager;
    struct Employee** subordinates;
    int subordinateCount;
} Employee;

// Function to create a new employee node
Employee* createEmployee(const char* name) {
    Employee* newEmployee = (Employee*)malloc(sizeof(Employee));
    if (newEmployee == NULL) {
        perror("Failed to allocate memory for new employee");
        exit(EXIT_FAILURE);
    }
    strncpy(newEmployee->name, name, NAME_LENGTH);
    newEmployee->manager = NULL;
    newEmployee->subordinates = NULL;
    newEmployee->subordinateCount = 0;
    return newEmployee;
}

// Function to add a subordinate to an employee
void addSubordinate(Employee* manager, Employee* subordinate) {
    manager->subordinates = (Employee**)realloc(manager->subordinates, 
                                                  sizeof(Employee*) * (manager->subordinateCount + 1));
    if (manager->subordinates == NULL) {
        perror("Failed to allocate memory for subordinates");
        exit(EXIT_FAILURE);
    }
    manager->subordinates[manager->subordinateCount] = subordinate;
    subordinate->manager = manager;
    manager->subordinateCount++;
}

// Function to display the organizational structure
void displayStructure(Employee* employee, int level) {
    for (int i = 0; i < level; i++) {
        printf("\t");
    }
    printf("Employee: %s\n", employee->name);

    for (int i = 0; i < employee->subordinateCount; i++) {
        displayStructure(employee->subordinates[i], level + 1);
    }
}

// Function to free the memory allocated for an employee and their subordinates
void freeEmployee(Employee* employee) {
    for (int i = 0; i < employee->subordinateCount; i++) {
        freeEmployee(employee->subordinates[i]);
    }
    free(employee->subordinates);
    free(employee);
}

int main() {
    // Create a root employee (CEO)
    Employee* ceo = createEmployee("Alice");

    // Create employees
    Employee* manager1 = createEmployee("Bob");
    Employee* manager2 = createEmployee("Charlie");
    Employee* employee1 = createEmployee("Dave");
    Employee* employee2 = createEmployee("Eve");

    // Build the organizational structure
    addSubordinate(ceo, manager1);
    addSubordinate(ceo, manager2);
    addSubordinate(manager1, employee1);
    addSubordinate(manager2, employee2);

    // Display the organization structure
    printf("Organizational Structure:\n");
    displayStructure(ceo, 0);

    // Free allocated memory
    freeEmployee(ceo);

    return 0;
}