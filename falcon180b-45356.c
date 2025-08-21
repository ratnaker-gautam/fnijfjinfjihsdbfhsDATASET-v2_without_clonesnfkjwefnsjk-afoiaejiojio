//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for a record in the database
typedef struct {
    char name[50];
    int age;
    float salary;
} Employee;

// Function to compare two records based on their age
int compare_age(const void *a, const void *b) {
    const Employee *emp1 = a;
    const Employee *emp2 = b;
    if (emp1->age < emp2->age) {
        return -1;
    } else if (emp1->age > emp2->age) {
        return 1;
    } else {
        return 0;
    }
}

// Function to compare two records based on their salary
int compare_salary(const void *a, const void *b) {
    const Employee *emp1 = a;
    const Employee *emp2 = b;
    if (emp1->salary < emp2->salary) {
        return -1;
    } else if (emp1->salary > emp2->salary) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    // Initialize the database with some records
    Employee employees[] = {
        {"Alice", 25, 50000.00},
        {"Bob", 30, 60000.00},
        {"Charlie", 35, 70000.00},
        {"David", 40, 80000.00},
        {"Eve", 45, 90000.00},
        {"Frank", 50, 100000.00}
    };
    int num_records = sizeof(employees) / sizeof(Employee);

    // Sort the records by age and then by salary
    qsort(employees, num_records, sizeof(Employee), compare_age);
    qsort(employees, num_records, sizeof(Employee), compare_salary);

    // Print the sorted records
    printf("Sorted by age and then by salary:\n");
    for (int i = 0; i < num_records; i++) {
        printf("%s (%d years old, $%.2f)\n", employees[i].name, employees[i].age, employees[i].salary);
    }

    return 0;
}