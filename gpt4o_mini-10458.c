//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_STRING_LENGTH 50

typedef struct {
    char name[MAX_STRING_LENGTH];
    int age;
    float salary;
} Employee;

// Function declarations
void load_data(Employee employees[], int *count);
void display_data(const Employee employees[], int count);
void filter_by_age(const Employee employees[], int count, int age_threshold);
void sort_by_salary(Employee employees[], int count);
void save_to_file(const Employee employees[], int count, const char *filename);
void display_menu();
int get_user_choice();

int main() {
    Employee employees[MAX_RECORDS];
    int count = 0;
    int choice;

    load_data(employees, &count);

    do {
        display_menu();
        choice = get_user_choice();

        switch (choice) {
            case 1:
                display_data(employees, count);
                break;
            case 2: {
                int age_threshold;
                printf("Enter age threshold: ");
                scanf("%d", &age_threshold);
                filter_by_age(employees, count, age_threshold);
                break;
            }
            case 3:
                sort_by_salary(employees, count);
                printf("Employees sorted by salary.\n");
                break;
            case 4:
                save_to_file(employees, count, "employees_data.txt");
                printf("Employee data saved to 'employees_data.txt'.\n");
                break;
            case 5:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 5);

    return 0;
}

void load_data(Employee employees[], int *count) {
    FILE *file = fopen("employees.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file for reading.\n");
        exit(1);
    }

    while (fscanf(file, "%49s %d %f", employees[*count].name, &employees[*count].age, &employees[*count].salary) != EOF) {
        (*count)++;
        if (*count >= MAX_RECORDS) break;
    }

    fclose(file);
}

void display_data(const Employee employees[], int count) {
    if (count == 0) {
        printf("No employee data available.\n");
        return;
    }

    printf("Name\t\tAge\tSalary\n");
    printf("----------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-15s %-5d %.2f\n", employees[i].name, employees[i].age, employees[i].salary);
    }
}

void filter_by_age(const Employee employees[], int count, int age_threshold) {
    printf("Employees older than %d:\n", age_threshold);
    printf("Name\t\tAge\tSalary\n");
    printf("----------------------------\n");

    for (int i = 0; i < count; i++) {
        if (employees[i].age > age_threshold) {
            printf("%-15s %-5d %.2f\n", employees[i].name, employees[i].age, employees[i].salary);
        }
    }
}

void sort_by_salary(Employee employees[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (employees[j].salary > employees[j + 1].salary) {
                Employee temp = employees[j];
                employees[j] = employees[j + 1];
                employees[j + 1] = temp;
            }
        }
    }
}

void save_to_file(const Employee employees[], int count, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Could not open file for writing.\n");
        exit(1);
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s %d %.2f\n", employees[i].name, employees[i].age, employees[i].salary);
    }

    fclose(file);
}

void display_menu() {
    printf("\n=== Employee Data Mining Menu ===\n");
    printf("1. Display all employee data\n");
    printf("2. Filter employees by age\n");
    printf("3. Sort employees by salary\n");
    printf("4. Save employee data to file\n");
    printf("5. Exit\n");
}

int get_user_choice() {
    int choice;
    printf("Enter your choice: ");
    scanf("%d", &choice);
    return choice;
}