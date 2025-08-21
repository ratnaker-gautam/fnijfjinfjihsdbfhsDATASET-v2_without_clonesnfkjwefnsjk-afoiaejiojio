//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the database structure
typedef struct {
    int id;
    char name[50];
    int age;
    double salary;
} Employee;

// Create a database of employees
Employee employees[] = {
    {1, "John Doe", 30, 50000},
    {2, "Jane Doe", 25, 40000},
    {3, "Peter Parker", 22, 30000},
    {4, "Mary Jane Watson", 20, 20000},
    {5, "Bruce Wayne", 40, 100000}
};

// Get the number of employees in the database
int num_employees = sizeof(employees) / sizeof(employees[0]);

// Print the database
void print_database() {
    printf("ID\tName\t\tAge\tSalary\n");
    for (int i = 0; i < num_employees; i++) {
        printf("%d\t%-20s\t%d\t%f\n", employees[i].id, employees[i].name, employees[i].age, employees[i].salary);
    }
}

// Get the average age of the employees
double get_average_age() {
    double total_age = 0;
    for (int i = 0; i < num_employees; i++) {
        total_age += employees[i].age;
    }
    return total_age / num_employees;
}

// Get the average salary of the employees
double get_average_salary() {
    double total_salary = 0;
    for (int i = 0; i < num_employees; i++) {
        total_salary += employees[i].salary;
    }
    return total_salary / num_employees;
}

// Get the maximum salary of the employees
double get_max_salary() {
    double max_salary = employees[0].salary;
    for (int i = 1; i < num_employees; i++) {
        if (employees[i].salary > max_salary) {
            max_salary = employees[i].salary;
        }
    }
    return max_salary;
}

// Get the minimum salary of the employees
double get_min_salary() {
    double min_salary = employees[0].salary;
    for (int i = 1; i < num_employees; i++) {
        if (employees[i].salary < min_salary) {
            min_salary = employees[i].salary;
        }
    }
    return min_salary;
}

// Main function
int main() {
    // Print the database
    print_database();

    // Get the average age of the employees
    double average_age = get_average_age();
    printf("Average age: %.2f\n", average_age);

    // Get the average salary of the employees
    double average_salary = get_average_salary();
    printf("Average salary: %.2f\n", average_salary);

    // Get the maximum salary of the employees
    double max_salary = get_max_salary();
    printf("Maximum salary: %.2f\n", max_salary);

    // Get the minimum salary of the employees
    double min_salary = get_min_salary();
    printf("Minimum salary: %.2f\n", min_salary);

    return 0;
}