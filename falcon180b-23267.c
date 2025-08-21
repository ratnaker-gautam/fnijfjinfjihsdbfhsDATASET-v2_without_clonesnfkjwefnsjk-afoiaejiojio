//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_NAME_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    float salary;
} Person;

typedef struct {
    char name[MAX_NAME_LEN];
    int num_rows;
    int num_cols;
    Person **data;
} Table;

void create_table(Table *table, const char *name, int num_rows, int num_cols) {
    strncpy(table->name, name, MAX_NAME_LEN);
    table->num_rows = num_rows;
    table->num_cols = num_cols;
    table->data = (Person **)malloc(num_rows * sizeof(Person *));
    for (int i = 0; i < num_rows; i++) {
        table->data[i] = (Person *)malloc(num_cols * sizeof(Person));
    }
}

void destroy_table(Table *table) {
    for (int i = 0; i < table->num_rows; i++) {
        free(table->data[i]);
    }
    free(table->data);
}

int get_table_size(Table *table) {
    return table->num_rows * table->num_cols;
}

void print_table(Table *table) {
    printf("Table: %s\n", table->name);
    for (int i = 0; i < table->num_rows; i++) {
        for (int j = 0; j < table->num_cols; j++) {
            printf("%s %d %.2f\n", table->data[i][j].name, table->data[i][j].age, table->data[i][j].salary);
        }
    }
}

int main() {
    Table table;
    create_table(&table, "Employees", 5, 3);

    strcpy(table.data[0][0].name, "John");
    table.data[0][0].age = 30;
    table.data[0][0].salary = 50000.50;

    strcpy(table.data[1][0].name, "Jane");
    table.data[1][0].age = 28;
    table.data[1][0].salary = 45000.75;

    strcpy(table.data[2][0].name, "Mike");
    table.data[2][0].age = 35;
    table.data[2][0].salary = 60000.00;

    strcpy(table.data[3][0].name, "Emma");
    table.data[3][0].age = 25;
    table.data[3][0].salary = 40000.25;

    strcpy(table.data[4][0].name, "Peter");
    table.data[4][0].age = 40;
    table.data[4][0].salary = 55000.50;

    print_table(&table);

    destroy_table(&table);

    return 0;
}