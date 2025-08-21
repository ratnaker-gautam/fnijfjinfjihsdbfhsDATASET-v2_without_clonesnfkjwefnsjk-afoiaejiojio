//Falcon-180B DATASET v1.0 Category: Database querying ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a database record
typedef struct {
    int id;
    char name[50];
    char address[100];
    int phone_number;
} Record;

// Define the structure of a database table
typedef struct {
    int num_records;
    Record records[100];
} Table;

// Create a new record with the specified ID and data
Record create_record(int id, char* name, char* address, int phone_number) {
    Record record;
    record.id = id;
    strcpy(record.name, name);
    strcpy(record.address, address);
    record.phone_number = phone_number;
    return record;
}

// Create a new table with the specified number of records
Table create_table(int num_records) {
    Table table;
    table.num_records = num_records;
    for (int i = 0; i < num_records; i++) {
        table.records[i] = create_record(i+1, "John Doe", "123 Main St", 5551234);
    }
    return table;
}

// Print the contents of a record
void print_record(Record record) {
    printf("ID: %d\n", record.id);
    printf("Name: %s\n", record.name);
    printf("Address: %s\n", record.address);
    printf("Phone Number: %d\n", record.phone_number);
}

// Print the contents of a table
void print_table(Table table) {
    for (int i = 0; i < table.num_records; i++) {
        print_record(table.records[i]);
    }
}

// Query the table for records that match the specified criteria
void query_table(Table table, char* name_criteria, int phone_criteria) {
    for (int i = 0; i < table.num_records; i++) {
        if (strcmp(table.records[i].name, name_criteria) == 0 && table.records[i].phone_number == phone_criteria) {
            print_record(table.records[i]);
        }
    }
}

int main() {
    Table table = create_table(5);
    print_table(table);

    query_table(table, "John Doe", 5551234);

    return 0;
}