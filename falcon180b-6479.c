//Falcon-180B DATASET v1.0 Category: Database querying ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int id;
} Record;

typedef struct {
    Record records[MAX_ROWS];
    int num_records;
} Table;

void create_table(Table* table) {
    table->num_records = 0;
}

int add_record(Table* table, char* name, int id) {
    if (table->num_records >= MAX_ROWS) {
        printf("Table is full.\n");
        return -1;
    }

    strncpy(table->records[table->num_records].name, name, MAX_NAME_LEN);
    table->records[table->num_records].id = id;
    table->num_records++;

    return 0;
}

int query_table(Table* table, char* name) {
    int i;
    for (i = 0; i < table->num_records; i++) {
        if (strcmp(table->records[i].name, name) == 0) {
            printf("ID: %d\n", table->records[i].id);
            return 0;
        }
    }

    printf("Record not found.\n");
    return -1;
}

int main() {
    Table my_table;
    create_table(&my_table);

    add_record(&my_table, "John Doe", 1);
    add_record(&my_table, "Jane Doe", 2);

    query_table(&my_table, "John Doe");
    query_table(&my_table, "Jane Doe");
    query_table(&my_table, "Not Found");

    return 0;
}