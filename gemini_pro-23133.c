//GEMINI-pro DATASET v1.0 Category: File handling ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom data structure for storing a record
typedef struct {
    char name[50];
    int age;
    char email[50];
} Record;

// Function to read records from a file
void readRecords(FILE *fp, Record records[]) {
    int i = 0;
    while (fscanf(fp, "%s %d %s", records[i].name, &records[i].age, records[i].email) != EOF) {
        i++;
    }
}

// Function to write records to a file
void writeRecords(FILE *fp, Record records[], int numRecords) {
    for (int i = 0; i < numRecords; i++) {
        fprintf(fp, "%s %d %s\n", records[i].name, records[i].age, records[i].email);
    }
}

// Function to compare two records
int compareRecords(const void *a, const void *b) {
    const Record *r1 = (const Record *)a;
    const Record *r2 = (const Record *)b;

    return strcmp(r1->name, r2->name);
}

// Function to print a record
void printRecord(Record record) {
    printf("%s %d %s\n", record.name, record.age, record.email);
}

int main() {
    // Open the input file
    FILE *fp = fopen("input.txt", "r");
    if (fp == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    // Read the records from the input file
    Record records[100];
    int numRecords;
    numRecords = fread(records, sizeof(Record), 100, fp);
    fclose(fp);

    // Sort the records by name
    qsort(records, numRecords, sizeof(Record), compareRecords);

    // Open the output file
    fp = fopen("output.txt", "w");
    if (fp == NULL) {
        perror("Error opening output file");
        return EXIT_FAILURE;
    }

    // Write the sorted records to the output file
    fwrite(records, sizeof(Record), numRecords, fp);
    fclose(fp);

    // Print the sorted records to the console
    for (int i = 0; i < numRecords; i++) {
        printRecord(records[i]);
    }

    return EXIT_SUCCESS;
}