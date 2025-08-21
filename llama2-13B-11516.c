//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define DATABASE_SIZE 100000
#define RECORD_SIZE 50

// Struct to represent a record in the database
struct record {
    char name[50];
    int age;
};

// Function to initialize the database
void init_database() {
    // Create an array to store the records
    struct record records[DATABASE_SIZE];

    // Initialize each record with random data
    for (int i = 0; i < DATABASE_SIZE; i++) {
        records[i].name[0] = 'a' + (rand() % 26);
        records[i].age = rand() % 100;
    }

    // Create a file to store the database
    int fd = open("database.dat", O_RDWR | O_CREAT, 0644);

    // Write the records to the file
    for (int i = 0; i < DATABASE_SIZE; i++) {
        write(fd, records[i].name, strlen(records[i].name));
        write(fd, &records[i].age, sizeof(int));
    }

    // Close the file
    close(fd);
}

// Function to search the database for a specific record
struct record* search_database(char* name) {
    // Open the database file
    int fd = open("database.dat", O_RDONLY, 0644);

    // Read the records from the file
    struct record* records = (struct record*) mmap(NULL, DATABASE_SIZE * sizeof(struct record), PROT_READ, MAP_FILE | MAP_PRIVATE, fd, 0);

    // Search the records for the one with the given name
    for (int i = 0; i < DATABASE_SIZE; i++) {
        if (strcmp(records[i].name, name) == 0) {
            // Found the record, return it
            return &records[i];
        }
    }

    // Not found, return NULL
    return NULL;
}

// Function to insert a new record into the database
void insert_record(char* name, int age) {
    // Open the database file
    int fd = open("database.dat", O_RDWR | O_CREAT, 0644);

    // Allocate memory for the new record
    struct record* new_record = (struct record*) malloc(sizeof(struct record));

    // Copy the name and age into the new record
    strcpy(new_record->name, name);
    new_record->age = age;

    // Write the new record to the file
    write(fd, new_record->name, strlen(new_record->name));
    write(fd, &new_record->age, sizeof(int));

    // Advance the file pointer to the end of the file
    lseek(fd, 0, SEEK_END);

    // Close the file
    close(fd);
}

// Function to delete a record from the database
void delete_record(char* name) {
    // Open the database file
    int fd = open("database.dat", O_RDWR, 0644);

    // Search for the record with the given name
    struct record* record = search_database(name);

    // If the record is found, delete it
    if (record != NULL) {
        // Write the record to be deleted to the end of the file
        write(fd, record->name, strlen(record->name));
        write(fd, &record->age, sizeof(int));

        // Advance the file pointer to the end of the file
        lseek(fd, 0, SEEK_END);

        // Close the file
        close(fd);
    }
}

int main() {
    // Initialize the database
    init_database();

    // Search for a record
    struct record* record = search_database("Alice");

    // Print the record found
    if (record != NULL) {
        printf("Record found: %s, age %d\n", record->name, record->age);
    } else {
        printf("Record not found\n");
    }

    // Insert a new record
    insert_record("Bob", 30);

    // Delete a record
    delete_record("Alice");

    return 0;
}