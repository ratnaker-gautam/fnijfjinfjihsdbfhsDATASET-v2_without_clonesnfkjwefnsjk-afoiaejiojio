//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMPLOYEES 100
#define NAME_LENGTH 50

// Structure to hold employee information
typedef struct {
    int id;
    char name[NAME_LENGTH];
} Employee;

// Function prototypes
void initializeEmployeeList(Employee employees[], int *count);
void displayEmployees(Employee employees[], int count);
int searchEmployeeById(Employee employees[], int count, int id);
void addEmployee(Employee employees[], int *count);
void displayMenu();
void handleUserChoice(int choice, Employee employees[], int *count);

int main() {
    Employee employees[MAX_EMPLOYEES];
    int employeeCount = 0;
    initializeEmployeeList(employees, &employeeCount);
    
    int userChoice;
    do {
        displayMenu();
        printf("Please select an option (0 to exit): ");
        scanf("%d", &userChoice);
        handleUserChoice(userChoice, employees, &employeeCount);
    } while (userChoice != 0);
    
    return 0;
}

void initializeEmployeeList(Employee employees[], int *count) {
    // Example data (Pre-loaded employees)
    employees[0].id = 1;
    strcpy(employees[0].name, "Alice Smith");
    employees[1].id = 2;
    strcpy(employees[1].name, "Bob Johnson");
    employees[2].id = 3;
    strcpy(employees[2].name, "Charlie Brown");
    *count = 3; // Initial number of employees
}

void displayEmployees(Employee employees[], int count) {
    printf("\nEmployee List:\n");
    printf("-------------------\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d, Name: %s\n", employees[i].id, employees[i].name);
    }
    printf("-------------------\n");
}

int searchEmployeeById(Employee employees[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (employees[i].id == id) {
            return i; // Return index if found
        }
    }
    return -1; // Not found
}

void addEmployee(Employee employees[], int *count) {
    if (*count >= MAX_EMPLOYEES) {
        printf("Employee list is full. Cannot add more employees.\n");
        return;
    }
    
    int newId;
    printf("Enter ID for new employee: ");
    scanf("%d", &newId);
    
    // Check for duplicate ID
    if (searchEmployeeById(employees, *count, newId) != -1) {
        printf("Employee with ID %d already exists! Please choose a different ID.\n", newId);
        return;
    }
    
    printf("Enter name for new employee: ");
    getchar(); // Consume newline from previous input
    fgets(employees[*count].name, NAME_LENGTH, stdin);
    employees[*count].name[strcspn(employees[*count].name, "\n")] = '\0'; // Remove newline
    employees[*count].id = newId;
    
    (*count)++;
    printf("Employee added successfully!\n");
}

void displayMenu() {
    printf("\n--- Employee Management System ---\n");
    printf("1. Display Employees\n");
    printf("2. Add Employee\n");
    printf("3. Search Employee by ID\n");
    printf("0. Exit\n");
}

void handleUserChoice(int choice, Employee employees[], int *count) {
    switch (choice) {
        case 1:
            displayEmployees(employees, *count);
            break;
        case 2:
            addEmployee(employees, count);
            break;
        case 3: {
            int searchId;
            printf("Enter Employee ID to search: ");
            scanf("%d", &searchId);
            int index = searchEmployeeById(employees, *count, searchId);
            if (index != -1) {
                printf("Employee found - ID: %d, Name: %s\n", employees[index].id, employees[index].name);
            } else {
                printf("Employee with ID %d not found.\n", searchId);
            }
            break;
        }
        case 0:
            printf("Exiting the system. Goodbye!\n");
            break;
        default:
            printf("Invalid choice! Please try again.\n");
            break;
    }
}