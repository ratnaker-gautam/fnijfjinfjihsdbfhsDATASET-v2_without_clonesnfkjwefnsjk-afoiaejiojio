//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_DATA_LEN 100
#define MAX_INDEX_LEN 100

typedef struct {
    char data[MAX_DATA_LEN];
    int index_len;
    char index[MAX_INDEX_LEN];
} Row;

typedef struct {
    int num_rows;
    int num_cols;
    Row rows[MAX_ROWS];
} Table;

void create_table(Table *table, int num_rows, int num_cols) {
    table->num_rows = num_rows;
    table->num_cols = num_cols;
    for (int i = 0; i < num_rows; i++) {
        table->rows[i].index_len = 0;
        strcpy(table->rows[i].index, "");
    }
}

void add_row(Table *table, int row_num, char *data, char *index) {
    strcpy(table->rows[row_num].data, data);
    strcpy(table->rows[row_num].index, index);
    table->rows[row_num].index_len = strlen(index);
}

void print_table(Table *table) {
    for (int i = 0; i < table->num_rows; i++) {
        printf("Row %d: ", i+1);
        printf("Data: %s\n", table->rows[i].data);
        printf("Index: %s\n", table->rows[i].index);
        printf("\n");
    }
}

void search_index(Table *table, char *search_index) {
    char search_key[MAX_INDEX_LEN];
    strcpy(search_key, search_index);
    for (int i = 0; i < table->num_rows; i++) {
        if (strstr(table->rows[i].index, search_key)) {
            printf("Match found in row %d\n", i+1);
        }
    }
}

int main() {
    Table table;
    create_table(&table, 5, 3);
    add_row(&table, 0, "John Doe", "123");
    add_row(&table, 1, "Jane Doe", "456");
    add_row(&table, 2, "Bob Smith", "789");
    add_row(&table, 3, "Alice Smith", "101");
    add_row(&table, 4, "Charlie Brown", "555");
    print_table(&table);
    search_index(&table, "456");
    search_index(&table, "101");
    return 0;
}