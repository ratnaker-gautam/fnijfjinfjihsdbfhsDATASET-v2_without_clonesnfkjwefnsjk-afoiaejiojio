//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Defining the structure of a record
typedef struct {
    int id;
    char name[50];
    char address[100];
    float salary;
} Record;

// Defining the structure of a table
typedef struct {
    int num_records;
    Record records[100];
} Table;

// Function to add a record to the table
void add_record(Table *table, Record record) {
    table->records[table->num_records++] = record;
}

// Function to delete a record from the table
void delete_record(Table *table, int id) {
    int i;
    for (i = 0; i < table->num_records; i++) {
        if (table->records[i].id == id) {
            table->num_records--;
            memmove(&table->records[i], &table->records[i+1], sizeof(Record) * (table->num_records - i));
            break;
        }
    }
}

// Function to search for a record in the table
Record search_record(Table *table, int id) {
    int i;
    for (i = 0; i < table->num_records; i++) {
        if (table->records[i].id == id) {
            return table->records[i];
        }
    }
    return (Record) {0, "", "", 0.0};
}

// Function to print the table
void print_table(Table *table) {
    int i;
    for (i = 0; i < table->num_records; i++) {
        printf("ID: %d, Name: %s, Address: %s, Salary: %.2f\n", table->records[i].id, table->records[i].name, table->records[i].address, table->records[i].salary);
    }
}

int main() {
    // Initialize the table
    Table table = {0};

    // Add some records to the table
    add_record(&table, (Record) {1, "Alice", "123 Main St.", 50000.00});
    add_record(&table, (Record) {2, "Bob", "456 Elm St.", 60000.00});
    add_record(&table, (Record) {3, "Charlie", "789 Oak St.", 70000.00});

    // Print the table
    print_table(&table);

    // Search for a record
    Record record = search_record(&table, 2);
    if (record.id!= 0) {
        printf("Found record with ID %d\n", record.id);
    } else {
        printf("Record not found\n");
    }

    // Delete a record
    delete_record(&table, 2);

    // Print the table again
    print_table(&table);

    return 0;
}