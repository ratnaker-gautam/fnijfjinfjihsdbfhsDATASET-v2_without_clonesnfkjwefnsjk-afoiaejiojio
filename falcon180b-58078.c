//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100

typedef struct {
    char name[50];
    int id;
    float salary;
} Employee;

void createTable(char tableName[50]) {
    FILE *fp;
    fp = fopen(tableName, "wb");
    if (fp == NULL) {
        printf("Error: Could not create table\n");
        exit(0);
    }
    fclose(fp);
}

void insertRecord(char tableName[50], Employee emp) {
    FILE *fp;
    fp = fopen(tableName, "ab");
    if (fp == NULL) {
        printf("Error: Could not open table\n");
        exit(0);
    }
    fwrite(&emp, sizeof(Employee), 1, fp);
    fclose(fp);
}

void displayRecord(FILE *fp, Employee emp) {
    printf("Name: %s\n", emp.name);
    printf("ID: %d\n", emp.id);
    printf("Salary: %.2f\n", emp.salary);
}

int main() {
    char tableName[50] = "employees.dat";
    createTable(tableName);

    Employee emp1 = {"John Doe", 1, 50000.00};
    Employee emp2 = {"Jane Smith", 2, 60000.00};

    insertRecord(tableName, emp1);
    insertRecord(tableName, emp2);

    FILE *fp;
    fp = fopen(tableName, "rb");
    if (fp == NULL) {
        printf("Error: Could not open table\n");
        exit(0);
    }

    while (fread(&emp1, sizeof(Employee), 1, fp) == 1) {
        displayRecord(fp, emp1);
    }

    fclose(fp);

    return 0;
}