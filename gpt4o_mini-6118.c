//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_NAME_LENGTH 50
#define MAX_FIELDS 10
#define MAX_FIELD_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    float salary;
} Employee;

typedef struct {
    Employee records[MAX_RECORDS];
    int count;
} EmployeeDatabase;

// Function prototypes
void addEmployee(EmployeeDatabase* db, const char* name, int age, float salary);
void displayEmployees(const EmployeeDatabase* db);
void filterBySalary(const EmployeeDatabase* db, float threshold);
void saveToFile(const EmployeeDatabase* db, const char* filename);
void loadFromFile(EmployeeDatabase* db, const char* filename);
void printMenu();

int main() {
    EmployeeDatabase db = { .count = 0 };
    char filename[] = "employees.txt";
    loadFromFile(&db, filename);
    
    int choice;
    while(1) {
        printMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline character
        
        switch(choice) {
            case 1: {
                char name[MAX_NAME_LENGTH];
                int age;
                float salary;
                printf("Enter name: ");
                fgets(name, MAX_NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // remove newline
                printf("Enter age: ");
                scanf("%d", &age);
                printf("Enter salary: ");
                scanf("%f", &salary);
                addEmployee(&db, name, age, salary);
                break;
            }
            case 2:
                displayEmployees(&db);
                break;
            case 3: {
                float threshold;
                printf("Enter salary threshold: ");
                scanf("%f", &threshold);
                filterBySalary(&db, threshold);
                break;
            }
            case 4:
                saveToFile(&db, filename);
                printf("Data saved to %s\n", filename);
                break;
            case 5:
                printf("Exiting...\n");
                exit(0);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void addEmployee(EmployeeDatabase* db, const char* name, int age, float salary) {
    if (db->count < MAX_RECORDS) {
        strncpy(db->records[db->count].name, name, MAX_NAME_LENGTH);
        db->records[db->count].age = age;
        db->records[db->count].salary = salary;
        db->count++;
        printf("Employee added successfully!\n");
    } else {
        printf("Database is full, cannot add more employees.\n");
    }
}

void displayEmployees(const EmployeeDatabase* db) {
    if (db->count == 0) {
        printf("No employees to display.\n");
        return;
    }
    printf("\n--- Employee Records ---\n");
    for (int i = 0; i < db->count; i++) {
        printf("Name: %s, Age: %d, Salary: %.2f\n", 
               db->records[i].name, 
               db->records[i].age, 
               db->records[i].salary);
    }
    printf("------------------------\n");
}

void filterBySalary(const EmployeeDatabase* db, float threshold) {
    printf("\n--- Employees with Salary > %.2f ---\n", threshold);
    int found = 0;
    for (int i = 0; i < db->count; i++) {
        if (db->records[i].salary > threshold) {
            printf("Name: %s, Age: %d, Salary: %.2f\n",
                   db->records[i].name,
                   db->records[i].age,
                   db->records[i].salary);
            found = 1;
        }
    }
    if (!found) {
        printf("No employees found with salary above %.2f.\n", threshold);
    }
    printf("-------------------------------\n");
}

void saveToFile(const EmployeeDatabase* db, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }
    for (int i = 0; i < db->count; i++) {
        fprintf(file, "%s,%d,%.2f\n", 
                db->records[i].name, 
                db->records[i].age, 
                db->records[i].salary);
    }
    fclose(file);
}

void loadFromFile(EmployeeDatabase* db, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("No existing file found. Starting fresh.\n");
        return;
    }
    while (fscanf(file, "%49[^,],%d,%f\n", 
                  db->records[db->count].name, 
                  &db->records[db->count].age, 
                  &db->records[db->count].salary) == 3) {
        db->count++;
    }
    fclose(file);
}

void printMenu() {
    printf("\n--- Employee Management System ---\n");
    printf("1. Add Employee\n");
    printf("2. Display Employees\n");
    printf("3. Filter Employees by Salary\n");
    printf("4. Save Employees to File\n");
    printf("5. Exit\n");
}