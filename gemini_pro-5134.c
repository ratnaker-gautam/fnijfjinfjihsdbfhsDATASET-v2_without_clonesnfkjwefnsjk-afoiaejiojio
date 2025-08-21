//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TABLES 10
#define MAX_ROWS 100
#define MAX_COLUMNS 10

typedef struct {
    char name[32];
    int num_rows;
    int num_cols;
    char data[MAX_ROWS][MAX_COLUMNS][32];
} table;

table tables[MAX_TABLES];
int num_tables = 0;

void create_table(char *name, int num_rows, int num_cols) {
    if (num_tables >= MAX_TABLES) {
        printf("Error: Too many tables\n");
        return;
    }

    strcpy(tables[num_tables].name, name);
    tables[num_tables].num_rows = num_rows;
    tables[num_tables].num_cols = num_cols;

    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_cols; j++) {
            strcpy(tables[num_tables].data[i][j], "");
        }
    }

    num_tables++;
}

void insert_row(char *table_name, int row_num, char **values) {
    int table_index = -1;

    for (int i = 0; i < num_tables; i++) {
        if (strcmp(tables[i].name, table_name) == 0) {
            table_index = i;
            break;
        }
    }

    if (table_index == -1) {
        printf("Error: Table not found\n");
        return;
    }

    if (row_num >= tables[table_index].num_rows) {
        printf("Error: Row number out of bounds\n");
        return;
    }

    for (int i = 0; i < tables[table_index].num_cols; i++) {
        strcpy(tables[table_index].data[row_num][i], values[i]);
    }
}

void select_rows(char *table_name, char *condition) {
    int table_index = -1;

    for (int i = 0; i < num_tables; i++) {
        if (strcmp(tables[i].name, table_name) == 0) {
            table_index = i;
            break;
        }
    }

    if (table_index == -1) {
        printf("Error: Table not found\n");
        return;
    }

    for (int i = 0; i < tables[table_index].num_rows; i++) {
        if (strcmp(condition, "") == 0 || strcmp(tables[table_index].data[i][0], condition) == 0) {
            for (int j = 0; j < tables[table_index].num_cols; j++) {
                printf("%s ", tables[table_index].data[i][j]);
            }
            printf("\n");
        }
    }
}

void delete_rows(char *table_name, char *condition) {
    int table_index = -1;

    for (int i = 0; i < num_tables; i++) {
        if (strcmp(tables[i].name, table_name) == 0) {
            table_index = i;
            break;
        }
    }

    if (table_index == -1) {
        printf("Error: Table not found\n");
        return;
    }

    for (int i = tables[table_index].num_rows - 1; i >= 0; i--) {
        if (strcmp(condition, "") == 0 || strcmp(tables[table_index].data[i][0], condition) == 0) {
            for (int j = i; j < tables[table_index].num_rows - 1; j++) {
                for (int k = 0; k < tables[table_index].num_cols; k++) {
                    strcpy(tables[table_index].data[j][k], tables[table_index].data[j + 1][k]);
                }
            }
            tables[table_index].num_rows--;
        }
    }
}

void update_rows(char *table_name, char *condition, char **values) {
    int table_index = -1;

    for (int i = 0; i < num_tables; i++) {
        if (strcmp(tables[i].name, table_name) == 0) {
            table_index = i;
            break;
        }
    }

    if (table_index == -1) {
        printf("Error: Table not found\n");
        return;
    }

    for (int i = 0; i < tables[table_index].num_rows; i++) {
        if (strcmp(condition, "") == 0 || strcmp(tables[table_index].data[i][0], condition) == 0) {
            for (int j = 1; j < tables[table_index].num_cols; j++) {
                strcpy(tables[table_index].data[i][j], values[j - 1]);
            }
        }
    }
}

int main() {
    create_table("students", 5, 3);
    insert_row("students", 0, (char *[]){"John", "Doe", "123 Main Street"});
    insert_row("students", 1, (char *[]){"Jane", "Doe", "456 Elm Street"});
    insert_row("students", 2, (char *[]){"Bob", "Smith", "789 Oak Street"});
    insert_row("students", 3, (char *[]){"Alice", "Jones", "1011 Maple Street"});
    insert_row("students", 4, (char *[]){"Tom", "Brown", "1213 Pine Street"});

    select_rows("students", "");

    delete_rows("students", "John Doe");

    select_rows("students", "");

    update_rows("students", "Bob Smith", (char *[]){"Robert", "Smith"});

    select_rows("students", "");

    return 0;
}