//Falcon-180B DATASET v1.0 Category: Database querying ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLUMNS 100
#define MAX_ROWS 1000
#define MAX_COLUMN_NAME_LENGTH 50
#define MAX_DATA_LENGTH 100

typedef struct {
    char column_name[MAX_COLUMN_NAME_LENGTH];
    int column_type;
} Column;

typedef struct {
    Column columns[MAX_COLUMNS];
    int num_columns;
    int num_rows;
    char data[MAX_ROWS][MAX_DATA_LENGTH];
} Table;

int main() {
    Table table;
    table.num_columns = 0;
    table.num_rows = 0;

    // Add columns to the table
    Column column1 = {"id", 1};
    Column column2 = {"name", 2};
    Column column3 = {"age", 3};
    table.columns[table.num_columns++] = column1;
    table.columns[table.num_columns++] = column2;
    table.columns[table.num_columns++] = column3;

    // Add data to the table
    strcpy(table.data[table.num_rows++], "1 John 25");
    strcpy(table.data[table.num_rows++], "2 Jane 30");
    strcpy(table.data[table.num_rows++], "3 Bob 40");

    // Query the table
    char query[MAX_COLUMN_NAME_LENGTH];
    strcpy(query, "SELECT * FROM table");
    printf("Query: %s\n", query);
    printf("ID   Name    Age\n");
    for (int i = 0; i < table.num_rows; i++) {
        printf("%d  %s  %d\n", table.data[i][0], table.data[i] + 1, table.data[i] + 2);
    }

    return 0;
}