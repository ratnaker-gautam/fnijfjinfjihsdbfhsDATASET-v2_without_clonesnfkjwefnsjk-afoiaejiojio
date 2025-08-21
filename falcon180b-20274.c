//Falcon-180B DATASET v1.0 Category: Database querying ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 100

// Define the structure of a database entry
typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} Entry;

// Define the structure of a database
typedef struct {
    Entry entries[MAX_ENTRIES];
    int num_entries;
} Database;

// Function to initialize a database
void init_database(Database* db) {
    db->num_entries = 0;
}

// Function to add an entry to the database
void add_entry(Database* db, char* name, char* value) {
    if (db->num_entries >= MAX_ENTRIES) {
        printf("Error: Database is full.\n");
        return;
    }
    strcpy(db->entries[db->num_entries].name, name);
    strcpy(db->entries[db->num_entries].value, value);
    db->num_entries++;
}

// Function to query the database
void query_database(Database* db, char* query) {
    int i;
    char* token;
    char* name;
    char* value;
    char* delimiter = " ";

    // Parse the query
    token = strtok(query, delimiter);
    name = token;
    while ((token = strtok(NULL, delimiter))!= NULL) {
        value = token;

        // Search for the entry
        for (i = 0; i < db->num_entries; i++) {
            if (strcmp(db->entries[i].name, name) == 0 && strcmp(db->entries[i].value, value) == 0) {
                printf("Entry found: %s = %s\n", db->entries[i].name, db->entries[i].value);
                break;
            }
        }
        if (i == db->num_entries) {
            printf("Entry not found.\n");
        }
    }
}

int main() {
    Database db;
    init_database(&db);
    add_entry(&db, "name", "John");
    add_entry(&db, "age", "30");
    add_entry(&db, "city", "New York");
    query_database(&db, "name John age 30");
    query_database(&db, "name John city New York");
    query_database(&db, "name Jane");
    return 0;
}