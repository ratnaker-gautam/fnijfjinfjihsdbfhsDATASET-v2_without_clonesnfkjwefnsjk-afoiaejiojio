//Falcon-180B DATASET v1.0 Category: Database querying ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structure for a record in the database
typedef struct {
    int id;
    char name[50];
    char address[100];
    int age;
} Record;

// Function to read records from a file into an array
void readRecords(Record* records, int numRecords, FILE* file) {
    fseek(file, 0, SEEK_SET); // Reset file pointer to beginning
    for (int i = 0; i < numRecords; i++) {
        fread(&records[i], sizeof(Record), 1, file);
    }
}

// Function to write a record to a file
void writeRecord(Record record, FILE* file) {
    fwrite(&record, sizeof(Record), 1, file);
}

// Function to sort an array of records by age in ascending order
void sortByAge(Record* records, int numRecords) {
    for (int i = 0; i < numRecords-1; i++) {
        for (int j = i+1; j < numRecords; j++) {
            if (records[j].age < records[i].age) {
                // Swap records[i] and records[j]
                Record temp = records[i];
                records[i] = records[j];
                records[j] = temp;
            }
        }
    }
}

// Function to search for a record by ID
Record* searchById(Record* records, int numRecords, int id) {
    for (int i = 0; i < numRecords; i++) {
        if (records[i].id == id) {
            return &records[i];
        }
    }
    return NULL;
}

// Function to print a record
void printRecord(Record record) {
    printf("ID: %d\nName: %s\nAddress: %s\nAge: %d\n", record.id, record.name, record.address, record.age);
}

int main() {
    Record records[100];
    int numRecords = 0;

    // Read records from a file
    FILE* file = fopen("database.bin", "rb");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }
    numRecords = fread(records, sizeof(Record), 100, file);
    fclose(file);

    // Sort records by age
    sortByAge(records, numRecords);

    // Print all records
    printf("All records:\n");
    for (int i = 0; i < numRecords; i++) {
        printRecord(records[i]);
    }

    // Search for a record by ID
    int idToSearch = 42;
    Record* foundRecord = searchById(records, numRecords, idToSearch);
    if (foundRecord == NULL) {
        printf("Record not found.\n");
    } else {
        printf("Found record:\n");
        printRecord(*foundRecord);
    }

    return 0;
}