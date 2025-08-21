//Falcon-180B DATASET v1.0 Category: Database querying ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_AGE 120
#define MAX_ROWS 1000
#define MAX_COLS 3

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

void create_table(Table *table) {
    table->num_rows = 0;
    table->num_cols = MAX_COLS;
}

int add_row(Table *table, Person row_data) {
    if (table->num_rows >= MAX_ROWS) {
        return -1; // Table is full
    }

    table->data[table->num_rows] = row_data;
    table->num_rows++;

    return 0;
}

int query_by_age(Table *table, int age) {
    int i;
    int num_results = 0;

    for (i = 0; i < table->num_rows; i++) {
        if (table->data[i].age == age) {
            printf("Name: %s, Age: %d, Gender: %c\n", table->data[i].name, table->data[i].age, table->data[i].gender);
            num_results++;
        }
    }

    if (num_results == 0) {
        printf("No results found.\n");
    }

    return num_results;
}

int main() {
    Table my_table;
    create_table(&my_table);

    add_row(&my_table, (Person) {"Alice", 25, 'F'});
    add_row(&my_table, (Person) {"Bob", 30, 'M'});
    add_row(&my_table, (Person) {"Charlie", 22, 'M'});

    query_by_age(&my_table, 25);

    return 0;
}