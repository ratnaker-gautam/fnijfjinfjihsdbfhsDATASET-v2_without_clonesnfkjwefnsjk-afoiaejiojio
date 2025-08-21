//Falcon-180B DATASET v1.0 Category: Data mining ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000

typedef struct {
    int id;
    char name[50];
    int age;
    float salary;
} Employee;

void createData(Employee *data, int rows, int cols) {
    srand(time(NULL));
    for (int i = 0; i < rows; i++) {
        data[i].id = i;
        sprintf(data[i].name, "Employee %d", i);
        data[i].age = rand() % 50 + 21;
        data[i].salary = rand() % 100000 + 50000;
    }
}

void printData(Employee *data, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        printf("ID: %d\n", data[i].id);
        printf("Name: %s\n", data[i].name);
        printf("Age: %d\n", data[i].age);
        printf("Salary: $%.2f\n\n", data[i].salary);
    }
}

void sortData(Employee *data, int rows, int cols, int (*compare)(const void *, const void *)) {
    qsort(data, rows, sizeof(Employee), compare);
}

int compareById(const void *a, const void *b) {
    return ((Employee *)a)->id - ((Employee *)b)->id;
}

int compareByAge(const void *a, const void *b) {
    return ((Employee *)a)->age - ((Employee *)b)->age;
}

int compareBySalary(const void *a, const void *b) {
    return ((Employee *)a)->salary - ((Employee *)b)->salary;
}

int main() {
    Employee data[MAX_ROWS];
    int numRows = 10;
    int numCols = 4;

    createData(data, numRows, numCols);
    printData(data, numRows, numCols);

    sortData(data, numRows, numCols, compareById);
    printf("Sorted by ID:\n");
    printData(data, numRows, numCols);

    sortData(data, numRows, numCols, compareByAge);
    printf("\nSorted by Age:\n");
    printData(data, numRows, numCols);

    sortData(data, numRows, numCols, compareBySalary);
    printf("\nSorted by Salary:\n");
    printData(data, numRows, numCols);

    return 0;
}