//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_RECORDS 1000
#define RECORD_SIZE 50

// Structure to hold a record
typedef struct record {
    char name[50];
    int age;
} record_t;

// Function to create a database file
void create_database(const char* filename) {
    int fd;
    char* map;
    record_t records[MAX_RECORDS];

    // Create the database file
    fd = open(filename, O_RDWR | O_CREAT, 0666);
    if (fd == -1) {
        perror("Error creating database file");
        exit(1);
    }

    // Mmap the database file
    map = mmap(NULL, MAX_RECORDS * RECORD_SIZE, PROT_READ | PROT_WRITE, MAP_FILE | MAP_PRIVATE, fd, 0);
    if (map == MAP_FAILED) {
        perror("Error mmapping database file");
        exit(1);
    }

    // Initialize the records
    for (int i = 0; i < MAX_RECORDS; i++) {
        records[i].name[0] = '\0';
        records[i].age = 0;
    }

    // Write the records to the database file
    for (int i = 0; i < MAX_RECORDS; i++) {
        snprintf(map + (i * RECORD_SIZE), RECORD_SIZE, "%s %d", records[i].name, records[i].age);
    }

    // Unmap the database file
    munmap(map, MAX_RECORDS * RECORD_SIZE);

    // Close the database file
    close(fd);
}

// Function to read from the database file
void read_database(const char* filename) {
    int fd;
    char* map;
    record_t records[MAX_RECORDS];

    // Open the database file
    fd = open(filename, O_RDONLY, 0666);
    if (fd == -1) {
        perror("Error opening database file");
        exit(1);
    }

    // Mmap the database file
    map = mmap(NULL, MAX_RECORDS * RECORD_SIZE, PROT_READ, MAP_FILE | MAP_PRIVATE, fd, 0);
    if (map == MAP_FAILED) {
        perror("Error mmapping database file");
        exit(1);
    }

    // Read the records from the database file
    for (int i = 0; i < MAX_RECORDS; i++) {
        snprintf(records[i].name, 50, "%s", map + (i * RECORD_SIZE));
        records[i].age = atoi(map + (i * RECORD_SIZE) + 1);
    }

    // Unmap the database file
    munmap(map, MAX_RECORDS * RECORD_SIZE);

    // Close the database file
    close(fd);
}

// Function to search for a record in the database
int search_database(const char* filename, const char* name) {
    int fd;
    char* map;
    record_t records[MAX_RECORDS];

    // Open the database file
    fd = open(filename, O_RDONLY, 0666);
    if (fd == -1) {
        perror("Error opening database file");
        exit(1);
    }

    // Mmap the database file
    map = mmap(NULL, MAX_RECORDS * RECORD_SIZE, PROT_READ, MAP_FILE | MAP_PRIVATE, fd, 0);
    if (map == MAP_FAILED) {
        perror("Error mmapping database file");
        exit(1);
    }

    // Search for the record in the database file
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(map + (i * RECORD_SIZE), name) == 0) {
            // Found the record, return its age
            return records[i].age;
        }
    }

    // Not found, return -1
    return -1;

    // Unmap the database file
    munmap(map, MAX_RECORDS * RECORD_SIZE);

    // Close the database file
    close(fd);
}

int main() {
    // Create the database file
    create_database("example.db");

    // Read from the database file
    read_database("example.db");

    // Search for a record in the database
    int age = search_database("example.db", "Alice");
    printf("Age of Alice: %d\n", age);

    return 0;
}