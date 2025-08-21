//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    float salary;
} Employee;

typedef struct Node {
    Employee* employee;
    struct Node* next;
} Node;

Node* head = NULL; // Head of the linked list
int total_allocated = 0; // To track total allocated memory

// Function to create a new employee
Employee* create_employee(int id, const char* name, float salary) {
    Employee* emp = (Employee*)malloc(sizeof(Employee));
    if (!emp) {
        fprintf(stderr, "Memory allocation failed for employee\n");
        exit(EXIT_FAILURE);
    }

    emp->id = id;
    strncpy(emp->name, name, sizeof(emp->name) - 1);
    emp->name[sizeof(emp->name) - 1] = '\0'; // Ensure null-termination
    emp->salary = salary;

    total_allocated += sizeof(Employee);
    return emp;
}

// Function to add an employee to the list
void add_employee(int id, const char* name, float salary) {
    // Create new employee
    Employee* emp = create_employee(id, name, salary);

    // Create a new node
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (!new_node) {
        fprintf(stderr, "Memory allocation failed for node\n");
        free(emp); // Clean up the allocated employee
        exit(EXIT_FAILURE);
    }

    new_node->employee = emp;
    new_node->next = head;
    head = new_node;
}

// Function to free an employee
void free_employee(Employee* emp) {
    if (emp) {
        total_allocated -= sizeof(Employee);
        free(emp);
    }
}

// Function to remove and free the last employee added
void remove_last_employee() {
    if (head == NULL) {
        printf("No employees to remove.\n");
        return;
    }

    Node* temp = head;
    head = head->next;

    free_employee(temp->employee);
    free(temp);
}

// Function to display all employees
void display_employees() {
    Node* temp = head;
    if (temp == NULL) {
        printf("No employees in the list.\n");
        return;
    }

    printf("Employee List:\n");
    while (temp != NULL) {
        printf("ID: %d, Name: %s, Salary: %.2f\n", temp->employee->id, temp->employee->name, temp->employee->salary);
        temp = temp->next;
    }
}

// Function to free all employees and the list
void free_all() {
    while (head != NULL) {
        remove_last_employee();
    }
}

// Function to show total allocated memory
void show_memory_status() {
    printf("Total allocated memory: %d bytes\n", total_allocated);
}

int main() {
    add_employee(1, "John Doe", 50000.00);
    add_employee(2, "Jane Smith", 60000.00);
    add_employee(3, "Alice Johnson", 70000.00);

    display_employees();
    show_memory_status();

    remove_last_employee(); // Remove last employee
    display_employees();
    show_memory_status();

    free_all(); // Clean up remaining employees
    show_memory_status();

    return 0;
}