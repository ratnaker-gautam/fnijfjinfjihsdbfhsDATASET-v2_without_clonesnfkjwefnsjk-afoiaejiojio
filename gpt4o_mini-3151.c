//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RECORDS 100
#define MAX_NAME_LEN 50
#define MAX_SALARY_LEN 16

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    char salary[MAX_SALARY_LEN];
} Employee;

void displayMenu();
void addEmployee(Employee employees[], int *count);
void displayEmployees(Employee employees[], int count);
void findRichEmployee(Employee employees[], int count);
void generateRandomSalary(char *salaryBuffer);

int main() {
    Employee employees[MAX_RECORDS];
    int count = 0;
    int choice;

    while (1) {
        displayMenu();
        printf("Chose wisely, young padawan: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addEmployee(employees, &count);
                break;
            case 2:
                displayEmployees(employees, count);
                break;
            case 3:
                findRichEmployee(employees, count);
                break;
            case 4:
                printf("Are you sure you want to quit? Y/N: ");
                char quitChoice;
                scanf(" %c", &quitChoice);
                if (quitChoice == 'Y' || quitChoice == 'y') {
                    printf("Goodbye, and remember: Don't eat yellow snow!\n");
                    return 0;
                }
                break;
            default:
                printf("That's not an option! Please choose a number between 1 and 4\n");
                break;
        }
    }

    return 0;
}

void displayMenu() {
    printf("\n--- Employee Management System ---\n");
    printf("1. Add Employee\n");
    printf("2. Display Employees\n");
    printf("3. Find Richest Employee\n");
    printf("4. Quit\n");
}

void addEmployee(Employee employees[], int *count) {
    if (*count >= MAX_RECORDS) {
        printf("Can't create more employees; they won't fit on a sticky note!\n");
    } else {
        printf("Enter employee name: ");
        scanf(" %49[^\n]", employees[*count].name); // Format: Scan up to 49 characters and ignore extra
        printf("Enter employee age: ");
        scanf("%d", &employees[*count].age);
        generateRandomSalary(employees[*count].salary); // Generate a random salary
        (*count)++;
        printf("Employee %s added! Salary is: %s\n", employees[*count - 1].name, employees[*count - 1].salary);
    }
}

void displayEmployees(Employee employees[], int count) {
    if (count == 0) {
        printf("No employees found! Were they all abducted by aliens?\n");
    } else {
        printf("\n--- Employee List ---\n");
        for (int i = 0; i < count; i++) {
            printf("Name: %s, Age: %d, Salary: %s\n", employees[i].name, employees[i].age, employees[i].salary);
        }
    }
}

void findRichEmployee(Employee employees[], int count) {
    if (count == 0) {
        printf("No employees to check! Time travel back and hire some!\n");
        return;
    }

    Employee richest = employees[0];
    for (int i = 1; i < count; i++) {
        long long currentSalary = atoll(employees[i].salary);
        long long richestSalary = atoll(richest.salary);
        if (currentSalary > richestSalary) {
            richest = employees[i];
        }
    }

    printf("The richest employee is: %s with a salary of: %s\n", richest.name, richest.salary);
}

void generateRandomSalary(char *salaryBuffer) {
    // Generate a random number for the salary (between 0 and 100000)
    srand(time(NULL));
    int salary = rand() % 100000; 
    snprintf(salaryBuffer, MAX_SALARY_LEN, "%d", salary);
}