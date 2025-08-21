//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
    int age;
    float salary;
} Employee;

typedef struct {
    Employee employees[MAX_RECORDS];
    int count;
} Database;

void add_employee(Database* db, const char* name, const char* email, int age, float salary) {
    if (db->count < MAX_RECORDS) {
        strncpy(db->employees[db->count].name, name, MAX_NAME_LEN);
        strncpy(db->employees[db->count].email, email, MAX_EMAIL_LEN);
        db->employees[db->count].age = age;
        db->employees[db->count].salary = salary;
        db->count++;
    } else {
        printf("Database is full! Cannot add more employees.\n");
    }
}

void display_employees(Database* db) {
    printf("\nEmployee Records:\n");
    printf("--------------------------------------------\n");
    printf("%-20s %-30s %-5s %-10s\n", "Name", "Email", "Age", "Salary");
    printf("--------------------------------------------\n");
    
    for (int i = 0; i < db->count; i++) {
        printf("%-20s %-30s %-5d %-10.2f\n", 
               db->employees[i].name, 
               db->employees[i].email, 
               db->employees[i].age, 
               db->employees[i].salary);
    }
    printf("--------------------------------------------\n");
}

void query_by_age(Database* db, int age_threshold) {
    printf("\nEmployees older than %d:\n", age_threshold);
    printf("--------------------------------------------\n");
    printf("%-20s %-30s %-5s %-10s\n", "Name", "Email", "Age", "Salary");
    printf("--------------------------------------------\n");

    for (int i = 0; i < db->count; i++) {
        if (db->employees[i].age > age_threshold) {
            printf("%-20s %-30s %-5d %-10.2f\n", 
                   db->employees[i].name, 
                   db->employees[i].email, 
                   db->employees[i].age, 
                   db->employees[i].salary);
        }
    }
    printf("--------------------------------------------\n");
}

void query_by_salary(Database* db, float salary_threshold) {
    printf("\nEmployees earning more than %.2f:\n", salary_threshold);
    printf("--------------------------------------------\n");
    printf("%-20s %-30s %-5s %-10s\n", "Name", "Email", "Age", "Salary");
    printf("--------------------------------------------\n");

    for (int i = 0; i < db->count; i++) {
        if (db->employees[i].salary > salary_threshold) {
            printf("%-20s %-30s %-5d %-10.2f\n", 
                   db->employees[i].name, 
                   db->employees[i].email, 
                   db->employees[i].age, 
                   db->employees[i].salary);
        }
    }
    printf("--------------------------------------------\n");
}

int main() {
    Database db;
    db.count = 0;

    // Adding employees
    add_employee(&db, "John Doe", "john.doe@example.com", 30, 50000.00);
    add_employee(&db, "Jane Smith", "jane.smith@example.com", 25, 60000.00);
    add_employee(&db, "Alice Johnson", "alice.j@example.com", 35, 70000.00);
    add_employee(&db, "Bob Brown", "bob.brown@example.com", 28, 45000.00);
    add_employee(&db, "Charlie White", "charlie.white@example.com", 45, 80000.00);
    add_employee(&db, "David Green", "david.green@example.com", 22, 30000.00);
    
    // Display all employees
    display_employees(&db);

    // Query by age
    query_by_age(&db, 30);

    // Query by salary
    query_by_salary(&db, 50000.00);
    
    return 0;
}