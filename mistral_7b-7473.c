//MISTRAL-7B DATASET v1.0 Category: Database simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_FIELDS 10
#define TABLE_SIZE (sizeof(struct record) * MAX_RECORDS)

typedef struct {
    char name[MAX_FIELDS];
    int age;
    float salary;
} record;

record database[MAX_RECORDS];
int current_record = 0;

void createTable() {
    printf("Creating table 'Employees'...\n");
    if (current_record >= MAX_RECORDS) {
        printf("Error: Table is full!\n");
        return;
    }
    printf("Table created successfully.\n");
}

void insertRecord(const char *name, int age, float salary) {
    if (current_record >= MAX_RECORDS) {
        printf("Error: Table is full!\n");
        return;
    }
    strcpy(database[current_record].name, name);
    database[current_record].age = age;
    database[current_record].salary = salary;
    current_record++;
    printf("Record inserted successfully.\n");
}

void selectRecord(const char *name) {
    for (int i = 0; i < current_record; i++) {
        if (strcmp(database[i].name, name) == 0) {
            printf("Name: %s\n", database[i].name);
            printf("Age: %d\n", database[i].age);
            printf("Salary: %.2f\n", database[i].salary);
            return;
        }
    }
    printf("Error: Record not found.\n");
}

void updateRecord(const char *name, int new_age, float new_salary) {
    for (int i = 0; i < current_record; i++) {
        if (strcmp(database[i].name, name) == 0) {
            database[i].age = new_age;
            database[i].salary = new_salary;
            printf("Record updated successfully.\n");
            return;
        }
    }
    printf("Error: Record not found.\n");
}

void deleteRecord(const char *name) {
    for (int i = 0; i < current_record; i++) {
        if (strcmp(database[i].name, name) == 0) {
            for (int j = i; j < current_record - 1; j++) {
                database[j] = database[j + 1];
            }
            current_record--;
            printf("Record deleted successfully.\n");
            return;
        }
    }
    printf("Error: Record not found.\n");
}

void printTable() {
    printf("Printing table 'Employees'...\n");
    for (int i = 0; i < current_record; i++) {
        printf("Name: %s\n", database[i].name);
        printf("Age: %d\n", database[i].age);
        printf("Salary: %.2f\n", database[i].salary);
        printf("\n");
    }
}

int main() {
    createTable();
    insertRecord("John Doe", 30, 5000.0);
    insertRecord("Jane Doe", 25, 6000.0);
    selectRecord("John Doe");
    updateRecord("John Doe", 35, 7000.0);
    selectRecord("John Doe");
    deleteRecord("Jane Doe");
    printTable();
    return 0;
}