//Falcon2-11B DATASET v1.0 Category: Database Indexing System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TABLE_SIZE 100
#define MAX_COLUMN_SIZE 20

typedef struct table_entry {
    char name[MAX_COLUMN_SIZE];
    int id;
} table_entry;

typedef struct table {
    int count;
    table_entry entries[MAX_TABLE_SIZE];
} table;

table tables[MAX_TABLE_SIZE];

void create_table(table *table, char *name) {
    table->count = 0;
    strcpy(table->entries[table->count].name, name);
    table->count++;
}

void insert_entry(table *table, char *name) {
    for (int i = 0; i < table->count; i++) {
        if (strcmp(table->entries[i].name, name) == 0) {
            table->entries[i].id++;
            return;
        }
    }

    table->count++;
    create_table(table, name);
}

void print_table(table *table) {
    printf("Table: %s\n", table->entries[0].name);
    for (int i = 1; i < table->count; i++) {
        printf("Entry %d: %s\n", i, table->entries[i].name);
    }
}

int main() {
    char table_name[MAX_COLUMN_SIZE];
    char entry_name[MAX_COLUMN_SIZE];

    printf("Enter table name: ");
    fgets(table_name, MAX_COLUMN_SIZE, stdin);

    printf("Enter entry name: ");
    fgets(entry_name, MAX_COLUMN_SIZE, stdin);

    int table_index = 0;
    for (int i = 0; i < MAX_TABLE_SIZE; i++) {
        if (strcmp(tables[i].entries[0].name, table_name) == 0) {
            table_index = i;
            break;
        }
    }

    if (table_index == MAX_TABLE_SIZE) {
        create_table(&tables[MAX_TABLE_SIZE - 1], table_name);
        table_index = MAX_TABLE_SIZE - 1;
    }

    insert_entry(&tables[table_index], entry_name);

    print_table(&tables[table_index]);

    return 0;
}