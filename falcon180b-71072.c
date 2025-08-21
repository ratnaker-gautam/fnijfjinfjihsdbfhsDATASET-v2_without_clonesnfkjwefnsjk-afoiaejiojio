//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records that can be stored in the database
#define MAX_RECORDS 100

// Define the structure of each record in the database
typedef struct {
    char name[50];
    int age;
    char address[100];
} Record;

// Open the database file for reading
FILE *openDatabaseForReading(char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error opening database file for reading: %s\n", filename);
        exit(1);
    }
    return file;
}

// Open the database file for writing
FILE *openDatabaseForWriting(char *filename) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Error opening database file for writing: %s\n", filename);
        exit(1);
    }
    return file;
}

// Read a record from the database file
Record readRecord(FILE *file) {
    Record record;
    fread(&record, sizeof(Record), 1, file);
    return record;
}

// Write a record to the database file
void writeRecord(FILE *file, Record record) {
    fwrite(&record, sizeof(Record), 1, file);
}

// Print the contents of the database file
void printDatabase(FILE *file) {
    Record record;
    while (fread(&record, sizeof(Record), 1, file) == 1) {
        printf("Name: %s\n", record.name);
        printf("Age: %d\n", record.age);
        printf("Address: %s\n", record.address);
        printf("\n");
    }
}

// Main function
int main() {
    // Open the database file for reading
    FILE *file = openDatabaseForReading("database.bin");

    // Print the contents of the database file
    printDatabase(file);

    // Close the database file
    fclose(file);

    return 0;
}