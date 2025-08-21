//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the database structure
typedef struct {
    int id;
    char name[50];
    int age;
    char address[100];
    char phone[20];
} person;

// Define the database
person database[] = {
    { 1, "John Doe", 30, "123 Main Street", "555-1212" },
    { 2, "Jane Doe", 25, "456 Elm Street", "555-1213" },
    { 3, "John Smith", 40, "789 Oak Street", "555-1214" },
    { 4, "Jane Smith", 35, "1011 Pine Street", "555-1215" },
    { 5, "John Brown", 50, "1213 Maple Street", "555-1216" },
};

// Define the number of records in the database
int num_records = sizeof(database) / sizeof(person);

// Print the database
void print_database() {
    for (int i = 0; i < num_records; i++) {
        printf("%d %s %d %s %s\n",
            database[i].id,
            database[i].name,
            database[i].age,
            database[i].address,
            database[i].phone);
    }
}

// Add a record to the database
void add_record(person new_record) {
    // Check if the database is full
    if (num_records == sizeof(database) / sizeof(person)) {
        printf("Error: Database is full.\n");
        return;
    }

    // Add the new record to the database
    database[num_records] = new_record;

    // Increment the number of records in the database
    num_records++;
}

// Delete a record from the database
void delete_record(int id) {
    // Find the record to be deleted
    int index = -1;
    for (int i = 0; i < num_records; i++) {
        if (database[i].id == id) {
            index = i;
            break;
        }
    }

    // Check if the record was found
    if (index == -1) {
        printf("Error: Record not found.\n");
        return;
    }

    // Delete the record from the database
    for (int i = index; i < num_records - 1; i++) {
        database[i] = database[i + 1];
    }

    // Decrement the number of records in the database
    num_records--;
}

// Update a record in the database
void update_record(person updated_record) {
    // Find the record to be updated
    int index = -1;
    for (int i = 0; i < num_records; i++) {
        if (database[i].id == updated_record.id) {
            index = i;
            break;
        }
    }

    // Check if the record was found
    if (index == -1) {
        printf("Error: Record not found.\n");
        return;
    }

    // Update the record in the database
    database[index] = updated_record;
}

// Search the database for a record
person search_record(int id) {
    // Find the record to be searched
    int index = -1;
    for (int i = 0; i < num_records; i++) {
        if (database[i].id == id) {
            index = i;
            break;
        }
    }

    // Check if the record was found
    if (index == -1) {
        person not_found = { -1, "", -1, "", "" };
        return not_found;
    }

    // Return the record
    return database[index];
}

// Main function
int main() {
    // Print the database
    printf("Database:\n");
    print_database();

    // Add a record to the database
    person new_record = { 6, "John Doe", 30, "123 Main Street", "555-1212" };
    add_record(new_record);

    // Print the database
    printf("\nDatabase after adding a record:\n");
    print_database();

    // Delete a record from the database
    int id_to_delete = 2;
    delete_record(id_to_delete);

    // Print the database
    printf("\nDatabase after deleting a record:\n");
    print_database();

    // Update a record in the database
    person updated_record = { 1, "John Doe", 31, "123 Main Street", "555-1212" };
    update_record(updated_record);

    // Print the database
    printf("\nDatabase after updating a record:\n");
    print_database();

    // Search the database for a record
    int id_to_search = 4;
    person found_record = search_record(id_to_search);

    // Print the found record
    printf("\nRecord found:\n");
    printf("%d %s %d %s %s\n",
        found_record.id,
        found_record.name,
        found_record.age,
        found_record.address,
        found_record.phone);

    return 0;
}