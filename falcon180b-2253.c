//Falcon-180B DATASET v1.0 Category: Database querying ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROWS 100
#define MAX_COLS 100

typedef struct {
    char name[MAX_COLS];
    int age;
} row_t;

typedef struct {
    row_t rows[MAX_ROWS];
    int num_rows;
    int num_cols;
} table_t;

void initialize_table(table_t *table)
{
    table->num_rows = 0;
    table->num_cols = 0;
}

void add_row(table_t *table, const char *name, int age)
{
    if (table->num_rows >= MAX_ROWS) {
        printf("Error: Table is full.\n");
        return;
    }

    row_t *new_row = &table->rows[table->num_rows];
    strcpy(new_row->name, name);
    new_row->age = age;

    table->num_rows++;

    if (table->num_cols == 0) {
        table->num_cols = strlen(name);
    } else if (strlen(name)!= table->num_cols) {
        printf("Error: Columns do not match.\n");
        return;
    }
}

void print_table(const table_t *table)
{
    printf("+----+------------------+\n");

    for (int i = 0; i < table->num_cols; i++) {
        printf("| ");
    }

    printf("|\n");

    for (int i = 0; i < table->num_rows; i++) {
        printf("| %-*s | %d |\n", table->num_cols, table->rows[i].name, table->rows[i].age);
    }

    printf("+----+------------------+\n");
}

int main()
{
    table_t table;
    initialize_table(&table);

    add_row(&table, "Alice", 25);
    add_row(&table, "Bob", 30);
    add_row(&table, "Charlie", 35);

    print_table(&table);

    return 0;
}