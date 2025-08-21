//Falcon-180B DATASET v1.0 Category: Database querying ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 50
#define MAX_QUERY_LEN 1000
#define MAX_ROWS 100
#define MAX_COLS 10

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    char gender;
} Person;

typedef struct {
    Person data[MAX_ROWS];
    int num_rows;
    int num_cols;
} Table;

void init_table(Table *table) {
    table->num_rows = 0;
    table->num_cols = 0;
}

int add_row(Table *table, Person *person) {
    if (table->num_rows >= MAX_ROWS) {
        return -1;
    }

    memcpy(&table->data[table->num_rows], person, sizeof(Person));
    table->num_rows++;

    return 0;
}

int add_col(Table *table, char *name) {
    if (table->num_cols >= MAX_COLS) {
        return -1;
    }

    strcpy(table->data[0].name, name);
    table->num_cols++;

    return 0;
}

int main() {
    Table table;
    init_table(&table);

    add_col(&table, "Name");
    add_col(&table, "Age");
    add_col(&table, "Gender");

    Person person1 = {"John", 25, 'M'};
    Person person2 = {"Jane", 30, 'F'};

    add_row(&table, &person1);
    add_row(&table, &person2);

    printf("Table:\n");
    printf("+----+-----+--------+\n");
    printf("| %s | %s | %s     |\n", table.data[0].name, table.data[1].name, table.data[2].name);
    printf("+----+-----+--------+\n");

    for (int i = 0; i < table.num_rows; i++) {
        printf("| %s | %d | %c |\n", table.data[i].name, table.data[i].age, table.data[i].gender);
    }

    printf("+----+-----+--------+\n");

    return 0;
}