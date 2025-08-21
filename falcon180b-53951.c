//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int id;
    char name[MAX_SIZE];
    int age;
    float salary;
} Employee;

void createTable(FILE *file) {
    fprintf(file, "ID\tName\tAge\tSalary\n");
}

void insertEmployee(FILE *file, Employee employee) {
    fprintf(file, "%d\t%s\t%d\t%.2f\n", employee.id, employee.name, employee.age, employee.salary);
}

void updateEmployee(FILE *file, Employee employee) {
    fprintf(file, "%d\t%s\t%d\t%.2f\n", employee.id, employee.name, employee.age, employee.salary);
}

void deleteEmployee(FILE *file, int id) {
    fprintf(file, "DELETE FROM table WHERE ID = %d\n", id);
}

void selectEmployee(FILE *file, int id) {
    fprintf(file, "SELECT * FROM table WHERE ID = %d\n", id);
}

int main() {
    FILE *database = fopen("database.txt", "w+");
    if (database == NULL) {
        printf("Error creating database file.\n");
        return 1;
    }

    createTable(database);

    Employee newEmployee = {1, "John Doe", 25, 50000};
    insertEmployee(database, newEmployee);

    newEmployee.id = 2;
    newEmployee.name[0] = 'J';
    newEmployee.age = 30;
    newEmployee.salary = 60000;
    updateEmployee(database, newEmployee);

    deleteEmployee(database, 1);

    selectEmployee(database, 2);

    fclose(database);

    return 0;
}