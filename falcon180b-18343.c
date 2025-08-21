//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000

typedef struct {
    char name[50];
    int age;
    float salary;
} Record;

void createTable(Record table[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            table[i][j].name[0] = '\0';
            table[i][j].age = 0;
            table[i][j].salary = 0.0;
        }
    }
}

void insertRecord(Record table[MAX_ROWS][MAX_COLS], int row, int col, char name[50], int age, float salary) {
    strcpy(table[row][col].name, name);
    table[row][col].age = age;
    table[row][col].salary = salary;
}

void printTable(Record table[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (table[i][j].name[0]!= '\0') {
                printf("%s %d %.2f\n", table[i][j].name, table[i][j].age, table[i][j].salary);
            }
        }
    }
}

int main() {
    Record table[MAX_ROWS][MAX_COLS];
    createTable(table);

    insertRecord(table, 0, 0, "John Doe", 25, 50000.50);
    insertRecord(table, 1, 0, "Jane Smith", 30, 60000.75);

    printTable(table);

    return 0;
}