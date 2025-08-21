//Falcon-180B DATASET v1.0 Category: File handling ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum number of records that can be stored in the file
#define MAX_RECORDS 100

// Define the structure for each record
typedef struct {
    int id;
    char name[50];
    float grade;
} Record;

// Function prototypes
void createFile(char *filename);
bool openFile(char *filename, FILE **file);
void writeRecord(Record record, FILE *file);
bool readRecord(Record *record, FILE *file);
void closeFile(FILE *file);

int main() {
    char filename[50] = "records.dat";
    FILE *file;

    // Create the file
    createFile(filename);

    // Open the file for writing
    if (openFile(filename, &file)) {
        // Write some records to the file
        Record record1 = {1, "John Doe", 85.5};
        Record record2 = {2, "Jane Doe", 90.0};
        writeRecord(record1, file);
        writeRecord(record2, file);

        // Close the file
        closeFile(file);
    }

    return 0;
}

void createFile(char *filename) {
    FILE *file;

    // Open the file for writing
    file = fopen(filename, "w");

    // Check if the file was opened successfully
    if (file == NULL) {
        printf("Error creating file: %s\n", filename);
        exit(1);
    }

    // Close the file
    fclose(file);
}

bool openFile(char *filename, FILE **file) {
    // Open the file for reading and writing
    *file = fopen(filename, "r+");

    // Check if the file was opened successfully
    if (*file == NULL) {
        printf("Error opening file: %s\n", filename);
        return false;
    }

    return true;
}

void writeRecord(Record record, FILE *file) {
    // Write the record to the file
    fwrite(&record, sizeof(Record), 1, file);
}

bool readRecord(Record *record, FILE *file) {
    // Read the record from the file
    if (fread(record, sizeof(Record), 1, file)!= 1) {
        printf("Error reading record\n");
        return false;
    }

    return true;
}

void closeFile(FILE *file) {
    // Close the file
    fclose(file);
}