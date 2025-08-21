//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RECORDS 100
#define MAX_FIELDS 5

// Struct to represent a record
struct record {
    char name[20];
    int age;
    char gender[5];
    int score;
};

// Function to read records from a file
struct record *read_records(const char *filename) {
    struct record *records = malloc(MAX_RECORDS * sizeof(struct record));
    int i = 0;
    FILE *file = fopen(filename, "r");

    // Read records from file
    while (i < MAX_RECORDS && fscanf(file, "%19s %d %4s %d", records[i].name, &records[i].age, records[i].gender, &records[i].score) == 4) {
        i++;
    }

    fclose(file);
    return records;
}

// Function to write records to a file
void write_records(const char *filename, struct record *records) {
    int i = 0;
    FILE *file = fopen(filename, "w");

    // Write records to file
    while (i < MAX_RECORDS) {
        fprintf(file, "%s %d %s %d\n", records[i].name, records[i].age, records[i].gender, records[i].score);
        i++;
    }

    fclose(file);
}

// Function to search for a record
struct record *search_record(struct record *records, int num_records, const char *name) {
    int i = 0;
    for (i = 0; i < num_records; i++) {
        if (strcmp(records[i].name, name) == 0) {
            return &records[i];
        }
    }

    return NULL;
}

int main() {
    // Read records from a file
    struct record *records = read_records("records.dat");

    // Search for a record
    struct record *found_record = search_record(records, MAX_RECORDS, "Alice");

    // Write the found record to a new file
    write_records("output.dat", found_record);

    // Free memory
    free(records);

    return 0;
}