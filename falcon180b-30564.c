//Falcon-180B DATASET v1.0 Category: Database querying ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of records that can be stored in the database
#define MAX_RECORDS 100

// Define the structure of a record in the database
typedef struct {
    int id;
    char name[50];
    char address[100];
    int phone_number;
} Record;

// Declare an array to store the records in the database
Record database[MAX_RECORDS];

// Declare a variable to keep track of the number of records in the database
int num_records = 0;

// Function to add a new record to the database
void add_record(Record record) {
    if (num_records >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }
    database[num_records] = record;
    num_records++;
}

// Function to display all records in the database
void display_records() {
    if (num_records == 0) {
        printf("Error: Database is empty.\n");
        return;
    }
    printf("ID\tName\tAddress\tPhone Number\n");
    for (int i = 0; i < num_records; i++) {
        printf("%d\t%s\t%s\t%d\n", database[i].id, database[i].name, database[i].address, database[i].phone_number);
    }
}

// Function to search for a record by ID
void search_by_id(int id) {
    for (int i = 0; i < num_records; i++) {
        if (database[i].id == id) {
            printf("ID: %d\nName: %s\nAddress: %s\nPhone Number: %d\n", database[i].id, database[i].name, database[i].address, database[i].phone_number);
            return;
        }
    }
    printf("Record not found.\n");
}

// Function to delete a record by ID
void delete_record(int id) {
    for (int i = 0; i < num_records; i++) {
        if (database[i].id == id) {
            for (int j = i; j < num_records - 1; j++) {
                database[j] = database[j + 1];
            }
            num_records--;
            return;
        }
    }
    printf("Record not found.\n");
}

// Main function
int main() {
    // Add some records to the database
    add_record((Record) {1, "John Doe", "123 Main St.", 5551234});
    add_record((Record) {2, "Jane Smith", "456 Maple Ave.", 5555678});

    // Display all records in the database
    display_records();

    // Search for a record by ID
    search_by_id(1);

    // Delete a record by ID
    delete_record(2);

    // Display all records in the database again
    display_records();

    return 0;
}