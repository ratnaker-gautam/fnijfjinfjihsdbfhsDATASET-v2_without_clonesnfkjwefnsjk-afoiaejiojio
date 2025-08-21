//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the database structure
typedef struct {
    int id;
    char name[50];
    int age;
    char gender;
    float salary;
} Employee;

// Create a database of employees
Employee employees[] = {
    {1, "John Smith", 30, 'M', 50000.00},
    {2, "Jane Doe", 25, 'F', 40000.00},
    {3, "Michael Jones", 40, 'M', 60000.00},
    {4, "Sarah Miller", 35, 'F', 55000.00},
    {5, "David Brown", 28, 'M', 45000.00}
};

// Get the number of employees in the database
int num_employees = sizeof(employees) / sizeof(employees[0]);

// Print the database
void print_database() {
    printf("ID\tName\tAge\tGender\tSalary\n");
    for (int i = 0; i < num_employees; i++) {
        printf("%d\t%s\t%d\t%c\t%.2f\n", employees[i].id, employees[i].name, employees[i].age, employees[i].gender, employees[i].salary);
    }
}

// Get the average age of the employees
float get_average_age() {
    float total_age = 0;
    for (int i = 0; i < num_employees; i++) {
        total_age += employees[i].age;
    }
    return total_age / num_employees;
}

// Get the average salary of the employees
float get_average_salary() {
    float total_salary = 0;
    for (int i = 0; i < num_employees; i++) {
        total_salary += employees[i].salary;
    }
    return total_salary / num_employees;
}

// Get the percentage of male employees
float get_percentage_male() {
    int num_male = 0;
    for (int i = 0; i < num_employees; i++) {
        if (employees[i].gender == 'M') {
            num_male++;
        }
    }
    return (float)num_male / num_employees * 100;
}

// Get the percentage of female employees
float get_percentage_female() {
    int num_female = 0;
    for (int i = 0; i < num_employees; i++) {
        if (employees[i].gender == 'F') {
            num_female++;
        }
    }
    return (float)num_female / num_employees * 100;
}

// Main function
int main() {
    // Print the database
    print_database();

    // Get the average age of the employees
    float average_age = get_average_age();
    printf("Average age: %.2f\n", average_age);

    // Get the average salary of the employees
    float average_salary = get_average_salary();
    printf("Average salary: %.2f\n", average_salary);

    // Get the percentage of male employees
    float percentage_male = get_percentage_male();
    printf("Percentage of male employees: %.2f%%\n", percentage_male);

    // Get the percentage of female employees
    float percentage_female = get_percentage_female();
    printf("Percentage of female employees: %.2f%%\n", percentage_female);

    return 0;
}