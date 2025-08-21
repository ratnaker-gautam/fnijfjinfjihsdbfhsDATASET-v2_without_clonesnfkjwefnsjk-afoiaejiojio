//Falcon-180B DATASET v1.0 Category: Database querying ; Style: real-life
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_ROW 100
#define MAX_COL 100
#define MAX_NAME_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    char gender;
} Student;

typedef struct {
    int num_rows;
    int num_cols;
    Student data[MAX_ROW][MAX_COL];
} StudentTable;

void init_table(StudentTable *table) {
    table->num_rows = 0;
    table->num_cols = 0;
    for (int i = 0; i < MAX_ROW; i++) {
        for (int j = 0; j < MAX_COL; j++) {
            table->data[i][j].age = 0;
        }
    }
}

int add_row(StudentTable *table) {
    if (table->num_rows >= MAX_ROW) {
        return -1;
    }
    table->num_rows++;
    return table->num_rows - 1;
}

int add_col(StudentTable *table) {
    if (table->num_cols >= MAX_COL) {
        return -1;
    }
    table->num_cols++;
    return table->num_cols - 1;
}

int add_student(StudentTable *table, int row, int col, char *name, int age, char gender) {
    if (row >= table->num_rows || col >= table->num_cols) {
        return -1;
    }
    strcpy(table->data[row][col].name, name);
    table->data[row][col].age = age;
    table->data[row][col].gender = gender;
    return 0;
}

int get_student(StudentTable *table, int row, int col, Student *student) {
    if (row >= table->num_rows || col >= table->num_cols) {
        return -1;
    }
    *student = table->data[row][col];
    return 0;
}

int main() {
    StudentTable table;
    init_table(&table);

    int row = add_row(&table);
    int col = add_col(&table);
    add_student(&table, row, col, "Alice", 20, 'F');

    row = add_row(&table);
    col = add_col(&table);
    add_student(&table, row, col, "Bob", 25, 'M');

    row = add_row(&table);
    col = add_col(&table);
    add_student(&table, row, col, "Charlie", 30, 'M');

    row = add_row(&table);
    col = add_col(&table);
    add_student(&table, row, col, "David", 35, 'M');

    Student student;
    int ret = get_student(&table, 2, 1, &student);
    if (ret == 0) {
        printf("Name: %s, Age: %d, Gender: %c\n", student.name, student.age, student.gender);
    }

    ret = get_student(&table, 3, 2, &student);
    if (ret == 0) {
        printf("Name: %s, Age: %d, Gender: %c\n", student.name, student.age, student.gender);
    }

    return 0;
}