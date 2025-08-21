//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: enthusiastic
// A simple database simulation program in C
// Written in an enthusiastic style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the structure for a record
typedef struct {
    int id;
    char name[20];
    char email[30];
} record;

// Function to create a new record
record create_record(int id, char* name, char* email) {
    record r;
    r.id = id;
    strcpy(r.name, name);
    strcpy(r.email, email);
    return r;
}

// Function to print a record
void print_record(record r) {
    printf("ID: %d\n", r.id);
    printf("Name: %s\n", r.name);
    printf("Email: %s\n", r.email);
}

// Function to add a record to the database
void add_record(record r, record* db, int* num_records) {
    if (*num_records >= 100) {
        printf("Database is full, cannot add more records.\n");
        return;
    }
    db[*num_records] = r;
    (*num_records)++;
}

// Function to search for a record by ID
record* find_record_by_id(record* db, int num_records, int id) {
    for (int i = 0; i < num_records; i++) {
        if (db[i].id == id) {
            return &db[i];
        }
    }
    return NULL;
}

// Function to search for a record by name
record* find_record_by_name(record* db, int num_records, char* name) {
    for (int i = 0; i < num_records; i++) {
        if (strcmp(db[i].name, name) == 0) {
            return &db[i];
        }
    }
    return NULL;
}

// Function to search for a record by email
record* find_record_by_email(record* db, int num_records, char* email) {
    for (int i = 0; i < num_records; i++) {
        if (strcmp(db[i].email, email) == 0) {
            return &db[i];
        }
    }
    return NULL;
}

// Function to update a record
void update_record(record* r, char* name, char* email) {
    strcpy(r->name, name);
    strcpy(r->email, email);
}

// Function to delete a record
void delete_record(record* r) {
    r->id = -1;
    strcpy(r->name, "");
    strcpy(r->email, "");
}

// Main function
int main() {
    // Initialize the database
    record db[100];
    int num_records = 0;

    // Add some records to the database
    add_record(create_record(1, "John", "john@example.com"), db, &num_records);
    add_record(create_record(2, "Jane", "jane@example.com"), db, &num_records);
    add_record(create_record(3, "Bob", "bob@example.com"), db, &num_records);

    // Print the records
    for (int i = 0; i < num_records; i++) {
        print_record(db[i]);
    }

    // Search for a record by ID
    record* r = find_record_by_id(db, num_records, 2);
    if (r != NULL) {
        print_record(*r);
    } else {
        printf("Record not found.\n");
    }

    // Search for a record by name
    r = find_record_by_name(db, num_records, "Jane");
    if (r != NULL) {
        print_record(*r);
    } else {
        printf("Record not found.\n");
    }

    // Search for a record by email
    r = find_record_by_email(db, num_records, "bob@example.com");
    if (r != NULL) {
        print_record(*r);
    } else {
        printf("Record not found.\n");
    }

    // Update a record
    r = find_record_by_id(db, num_records, 1);
    if (r != NULL) {
        update_record(r, "John Doe", "john.doe@example.com");
        print_record(*r);
    } else {
        printf("Record not found.\n");
    }

    // Delete a record
    r = find_record_by_id(db, num_records, 2);
    if (r != NULL) {
        delete_record(r);
        print_record(*r);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}