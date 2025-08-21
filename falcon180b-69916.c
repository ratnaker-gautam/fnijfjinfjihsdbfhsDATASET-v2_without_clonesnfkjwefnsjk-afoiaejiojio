//Falcon-180B DATASET v1.0 Category: Database querying ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATA 1000
#define MAX_KEY 1000
#define MAX_VALUE 200

// Define the structure of a database record
typedef struct {
    char key[MAX_KEY];
    char value[MAX_VALUE];
} Record;

// Define the structure of a database table
typedef struct {
    Record data[MAX_DATA];
    int num_records;
} Table;

// Function to initialize a new table
void init_table(Table *table) {
    table->num_records = 0;
}

// Function to add a new record to the table
void add_record(Table *table, char *key, char *value) {
    if (table->num_records >= MAX_DATA) {
        printf("Error: Table is full.\n");
        return;
    }
    strcpy(table->data[table->num_records].key, key);
    strcpy(table->data[table->num_records].value, value);
    table->num_records++;
}

// Function to query the table for a specific record
int query_record(Table *table, char *key) {
    for (int i = 0; i < table->num_records; i++) {
        if (strcmp(table->data[i].key, key) == 0) {
            printf("Record found:\n");
            printf("Key: %s\n", table->data[i].key);
            printf("Value: %s\n", table->data[i].value);
            return 1;
        }
    }
    printf("Record not found.\n");
    return 0;
}

// Function to print the entire table
void print_table(Table *table) {
    for (int i = 0; i < table->num_records; i++) {
        printf("Record %d:\n", i+1);
        printf("Key: %s\n", table->data[i].key);
        printf("Value: %s\n", table->data[i].value);
        printf("\n");
    }
}

int main() {
    Table table;
    init_table(&table);
    add_record(&table, "Name", "Alice");
    add_record(&table, "Age", "25");
    add_record(&table, "Occupation", "Programmer");
    print_table(&table);
    query_record(&table, "Age");
    query_record(&table, "Job");
    return 0;
}