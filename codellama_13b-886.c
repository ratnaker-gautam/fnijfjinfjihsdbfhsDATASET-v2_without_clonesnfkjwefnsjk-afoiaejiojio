//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: multivariable
// C Database Simulation Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Structures
typedef struct {
    char name[50];
    int age;
    float salary;
} Employee;

typedef struct {
    char name[50];
    int id;
    float balance;
} Account;

// Function prototypes
void createEmployee(Employee *emp, char *name, int age, float salary);
void createAccount(Account *acc, char *name, int id, float balance);
void printEmployee(Employee *emp);
void printAccount(Account *acc);

// Main function
int main() {
    // Declare variables
    Employee emp1, emp2;
    Account acc1, acc2;

    // Create employee 1
    createEmployee(&emp1, "John", 25, 50000.00);
    printEmployee(&emp1);

    // Create employee 2
    createEmployee(&emp2, "Jane", 30, 60000.00);
    printEmployee(&emp2);

    // Create account 1
    createAccount(&acc1, "Checking", 12345, 10000.00);
    printAccount(&acc1);

    // Create account 2
    createAccount(&acc2, "Savings", 67890, 20000.00);
    printAccount(&acc2);

    return 0;
}

// Function definitions
void createEmployee(Employee *emp, char *name, int age, float salary) {
    strcpy(emp->name, name);
    emp->age = age;
    emp->salary = salary;
}

void createAccount(Account *acc, char *name, int id, float balance) {
    strcpy(acc->name, name);
    acc->id = id;
    acc->balance = balance;
}

void printEmployee(Employee *emp) {
    printf("Employee: %s, %d, %.2f\n", emp->name, emp->age, emp->salary);
}

void printAccount(Account *acc) {
    printf("Account: %s, %d, %.2f\n", acc->name, acc->id, acc->balance);
}