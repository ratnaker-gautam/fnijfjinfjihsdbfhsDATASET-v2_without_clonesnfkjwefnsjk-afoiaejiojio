//Falcon-180B DATASET v1.0 Category: Database querying ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

typedef struct {
    char name[50];
    int age;
    float salary;
} employee;

void create_table(FILE *fp) {
    fprintf(fp, "CREATE TABLE IF NOT EXISTS employees (name VARCHAR(50), age INT, salary FLOAT);\n");
}

void insert_record(FILE *fp, employee emp) {
    fprintf(fp, "INSERT INTO employees VALUES ('%s', %d, %.2f);\n", emp.name, emp.age, emp.salary);
}

void update_record(FILE *fp, employee emp) {
    fprintf(fp, "UPDATE employees SET age = %d, salary = %.2f WHERE name = '%s';\n", emp.age, emp.salary, emp.name);
}

void delete_record(FILE *fp, char *name) {
    fprintf(fp, "DELETE FROM employees WHERE name = '%s';\n", name);
}

void select_record(FILE *fp, char *name) {
    fprintf(fp, "SELECT * FROM employees WHERE name = '%s';\n", name);
}

int main() {
    FILE *fp;
    fp = fopen("database.sql", "w");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }
    create_table(fp);
    employee emp1 = {"John", 30, 50000};
    insert_record(fp, emp1);
    employee emp2 = {"Jane", 25, 45000};
    insert_record(fp, emp2);
    emp1.age = 31;
    emp1.salary = 52000;
    update_record(fp, emp1);
    delete_record(fp, "Jane");
    select_record(fp, "John");
    fclose(fp);
    return 0;
}