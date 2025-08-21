//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the maximum length of a record
#define MAX_RECORD_LENGTH 100

// Define the maximum number of fields in a record
#define MAX_FIELDS 10

// Define the maximum length of a field
#define MAX_FIELD_LENGTH 100

// Define the structure of a record
typedef struct {
    char fields[MAX_FIELDS][MAX_FIELD_LENGTH];
} record;

// Define the structure of a database
typedef struct {
    record records[MAX_RECORDS];
    int num_records;
} database;

// Create a new database
database *create_database() {
    database *db = malloc(sizeof(database));
    db->num_records = 0;
    return db;
}

// Open a database from a file
database *open_database(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    database *db = create_database();

    char line[MAX_RECORD_LENGTH];
    while (fgets(line, MAX_RECORD_LENGTH, fp) != NULL) {
        // Parse the line into fields
        char *fields[MAX_FIELDS];
        int num_fields = 0;
        char *field = strtok(line, ",");
        while (field != NULL) {
            fields[num_fields++] = field;
            field = strtok(NULL, ",");
        }

        // Create a new record and add it to the database
        record record;
        for (int i = 0; i < num_fields; i++) {
            strcpy(record.fields[i], fields[i]);
        }
        add_record(db, record);
    }

    fclose(fp);

    return db;
}

// Close a database
void close_database(database *db) {
    free(db);
}

// Add a record to a database
void add_record(database *db, record record) {
    db->records[db->num_records++] = record;
}

// Get a record from a database by index
record get_record(database *db, int index) {
    return db->records[index];
}

// Find a record in a database by field value
record *find_record(database *db, char *field, char *value) {
    for (int i = 0; i < db->num_records; i++) {
        record record = get_record(db, i);
        for (int j = 0; j < MAX_FIELDS; j++) {
            if (strcmp(record.fields[j], field) == 0 && strcmp(record.fields[j], value) == 0) {
                return &record;
            }
        }
    }

    return NULL;
}

// Print a record
void print_record(record record) {
    for (int i = 0; i < MAX_FIELDS; i++) {
        printf("%s, ", record.fields[i]);
    }
    printf("\n");
}

// Print a database
void print_database(database *db) {
    for (int i = 0; i < db->num_records; i++) {
        record record = get_record(db, i);
        print_record(record);
    }
}

// Main function
int main() {
    // Create a new database
    database *db = create_database();

    // Add some records to the database
    record record1 = {"John", "Doe", "123 Main Street", "Anytown", "CA", "12345"};
    add_record(db, record1);
    record record2 = {"Jane", "Doe", "456 Elm Street", "Anytown", "CA", "67890"};
    add_record(db, record2);

    // Print the database
    print_database(db);

    // Find a record in the database by field value
    record *record = find_record(db, "Name", "Jane Doe");
    if (record != NULL) {
        // Print the record
        print_record(*record);
    } else {
        printf("Record not found.\n");
    }

    // Close the database
    close_database(db);

    return 0;
}