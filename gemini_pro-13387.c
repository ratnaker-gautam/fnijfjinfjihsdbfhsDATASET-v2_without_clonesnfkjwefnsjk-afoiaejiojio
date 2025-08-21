//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    char *value;
} Entry;

typedef struct {
    char *name;
    int num_entries;
    Entry *entries;
} Table;

typedef struct {
    char *name;
    int num_tables;
    Table *tables;
} Database;

Database *create_database(char *name) {
    Database *db = malloc(sizeof(Database));
    db->name = name;
    db->num_tables = 0;
    db->tables = NULL;
    return db;
}

void destroy_database(Database *db) {
    for (int i = 0; i < db->num_tables; i++) {
        Table *table = &db->tables[i];
        for (int j = 0; j < table->num_entries; j++) {
            Entry *entry = &table->entries[j];
            free(entry->name);
            free(entry->value);
        }
        free(table->name);
        free(table->entries);
    }
    free(db->name);
    free(db->tables);
    free(db);
}

Table *create_table(char *name) {
    Table *table = malloc(sizeof(Table));
    table->name = name;
    table->num_entries = 0;
    table->entries = NULL;
    return table;
}

void destroy_table(Table *table) {
    for (int i = 0; i < table->num_entries; i++) {
        Entry *entry = &table->entries[i];
        free(entry->name);
        free(entry->value);
    }
    free(table->name);
    free(table->entries);
    free(table);
}

Entry *create_entry(char *name, char *value) {
    Entry *entry = malloc(sizeof(Entry));
    entry->name = name;
    entry->value = value;
    return entry;
}

void destroy_entry(Entry *entry) {
    free(entry->name);
    free(entry->value);
    free(entry);
}

void add_table_to_database(Database *db, Table *table) {
    db->tables = realloc(db->tables, sizeof(Table) * (db->num_tables + 1));
    db->tables[db->num_tables] = *table;
    db->num_tables++;
}

void add_entry_to_table(Table *table, Entry *entry) {
    table->entries = realloc(table->entries, sizeof(Entry) * (table->num_entries + 1));
    table->entries[table->num_entries] = *entry;
    table->num_entries++;
}

void print_database(Database *db) {
    printf("Database: %s\n", db->name);
    for (int i = 0; i < db->num_tables; i++) {
        Table *table = &db->tables[i];
        printf("Table: %s\n", table->name);
        for (int j = 0; j < table->num_entries; j++) {
            Entry *entry = &table->entries[j];
            printf("Entry: %s = %s\n", entry->name, entry->value);
        }
    }
}

int main() {
    Database *db = create_database("MyDatabase");

    Table *table1 = create_table("Table1");
    Entry *entry1 = create_entry("Name", "John Doe");
    Entry *entry2 = create_entry("Age", "30");
    add_entry_to_table(table1, entry1);
    add_entry_to_table(table1, entry2);

    Table *table2 = create_table("Table2");
    Entry *entry3 = create_entry("Product", "Widget");
    Entry *entry4 = create_entry("Price", "$10.00");
    add_entry_to_table(table2, entry3);
    add_entry_to_table(table2, entry4);

    add_table_to_database(db, table1);
    add_table_to_database(db, table2);

    print_database(db);

    destroy_entry(entry1);
    destroy_entry(entry2);
    destroy_entry(entry3);
    destroy_entry(entry4);
    destroy_table(table1);
    destroy_table(table2);
    destroy_database(db);

    return 0;
}