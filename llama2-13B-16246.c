//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a database record
typedef struct {
    char *key;    // Key for the record
    char *value;  // Value associated with the key
    struct database *next; // Link to the next record
} database_record;

// Structure to represent a database
typedef struct {
    database_record *head; // Head of the database
    int size;           // Number of records in the database
} database;

// Function to create a new database
database *new_database() {
    database *db = (database *) malloc(sizeof(database));
    db->head = NULL;
    db->size = 0;
    return db;
}

// Function to insert a new record into the database
void insert_record(database *db, char *key, char *value) {
    database_record *new_record = (database_record *) malloc(sizeof(database_record));
    new_record->key = key;
    new_record->value = value;
    new_record->next = db->head;
    db->head = new_record;
    db->size++;
}

// Function to search for a record in the database
char *search_record(database *db, char *key) {
    database_record *current = db->head;
    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            return current->value;
        }
        current = current->next;
    }
    return NULL;
}

// Function to delete a record from the database
void delete_record(database *db, char *key) {
    database_record *current = db->head;
    database_record *prev = NULL;
    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            if (prev == NULL) {
                db->head = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            db->size--;
            return;
        }
        prev = current;
        current = current->next;
    }
}

// Function to traverse the database in a recursive manner
void traverse_database(database *db) {
    if (db->head == NULL) {
        printf("The database is empty.\n");
        return;
    }
    traverse_database_record(db->head);
}

// Function to traverse a single database record
void traverse_database_record(database_record *record) {
    printf("%s -> %s\n", record->key, record->value);
    if (record->next != NULL) {
        traverse_database_record(record->next);
    }
}

int main() {
    database *db = new_database();

    insert_record(db, "Alice", "alice@example.com");
    insert_record(db, "Bob", "bob@example.com");
    insert_record(db, "Charlie", "charlie@example.com");

    // Search for a record
    char *alice_value = search_record(db, "Alice");
    printf("Alice's value: %s\n", alice_value);

    // Delete a record
    delete_record(db, "Bob");

    // Traverse the database
    traverse_database(db);

    // Free the database
    free(db);

    return 0;
}