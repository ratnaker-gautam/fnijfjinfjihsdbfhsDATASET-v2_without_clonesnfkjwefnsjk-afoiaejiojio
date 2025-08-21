//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: light-weight
// Light-weight C database querying example program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structure for database records
typedef struct {
    int id;
    char name[256];
    char email[256];
} Record;

// Function to search for records based on name
int search_by_name(Record *records, int num_records, char *name) {
    for (int i = 0; i < num_records; i++) {
        if (strcmp(records[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to search for records based on email
int search_by_email(Record *records, int num_records, char *email) {
    for (int i = 0; i < num_records; i++) {
        if (strcmp(records[i].email, email) == 0) {
            return i;
        }
    }
    return -1;
}

// Main function
int main() {
    // Create a database of 5 records
    Record records[] = {
        {1, "John Doe", "johndoe@example.com"},
        {2, "Jane Doe", "janedoe@example.com"},
        {3, "Bob Smith", "bobsmith@example.com"},
        {4, "Alice Johnson", "alicejohnson@example.com"},
        {5, "John Johnson", "johnjohnson@example.com"}
    };
    int num_records = 5;

    // Search for a record based on name
    int index = search_by_name(records, num_records, "John Doe");
    if (index != -1) {
        printf("Found record with name 'John Doe' at index %d\n", index);
    } else {
        printf("Record with name 'John Doe' not found\n");
    }

    // Search for a record based on email
    index = search_by_email(records, num_records, "johndoe@example.com");
    if (index != -1) {
        printf("Found record with email 'johndoe@example.com' at index %d\n", index);
    } else {
        printf("Record with email 'johndoe@example.com' not found\n");
    }

    return 0;
}