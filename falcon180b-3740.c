//Falcon-180B DATASET v1.0 Category: Database querying ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_QUERY_LENGTH 100
#define MAX_COLUMNS 10
#define MAX_ROWS 100
#define MAX_COLUMN_NAME_LENGTH 20
#define MAX_ROW_LENGTH 200

typedef struct {
    char column_name[MAX_COLUMN_NAME_LENGTH];
    int column_index;
} column_t;

typedef struct {
    column_t columns[MAX_COLUMNS];
    int num_columns;
    char rows[MAX_ROWS][MAX_ROW_LENGTH];
    int num_rows;
} table_t;

void create_table(table_t* table, char* query) {
    char* token = strtok(query, " ");
    while (token!= NULL) {
        column_t column;
        strcpy(column.column_name, token);
        table->columns[table->num_columns].column_index = table->num_columns;
        table->columns[table->num_columns++].column_name[0] = toupper(column.column_name[0]);
    }
    table->num_columns = 0;
}

void add_row(table_t* table, char* query) {
    char* token = strtok(query, ",");
    int i = 0;
    while (token!= NULL) {
        strcpy(table->rows[table->num_rows][i], token);
        i++;
        token = strtok(NULL, ",");
    }
    table->num_rows++;
}

void print_table(table_t* table) {
    printf("+----+");
    for (int i = 0; i < table->num_columns; i++) {
        printf("+%s+", table->columns[i].column_name);
    }
    printf("\n");
    for (int i = 0; i < table->num_rows; i++) {
        printf("|");
        for (int j = 0; j < table->num_columns; j++) {
            printf(" %s |", table->rows[i][j]);
        }
        printf("\n");
    }
    printf("+----+\n");
}

int main() {
    table_t table;
    char query[MAX_QUERY_LENGTH];

    printf("Enter CREATE TABLE query:\n");
    fgets(query, MAX_QUERY_LENGTH, stdin);
    create_table(&table, query);

    printf("Enter INSERT INTO query:\n");
    fgets(query, MAX_QUERY_LENGTH, stdin);
    add_row(&table, query);

    printf("Enter SELECT * FROM query:\n");
    fgets(query, MAX_QUERY_LENGTH, stdin);
    print_table(&table);

    return 0;
}