//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RECORDS 1000
#define MAX_FIELDS 5

// Structure to store a single record
typedef struct {
    char name[50];
    int age;
    float height;
    double weight;
    char gender;
} record_t;

// Array to store all records
record_t records[MAX_RECORDS];

// Function to read records from a file
void read_records(const char* file_name) {
    FILE* file = fopen(file_name, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[100];
    while (fgets(line, 100, file)) {
        // Parse the line and store the fields in the record structure
        record_t* record = &records[sizeof(records) / sizeof(record_t) - 1];
        sscanf(line, "%s %d %f %lf %c", record->name, &record->age, &record->height, &record->weight, record->gender);
    }

    fclose(file);
}

// Function to write records to a file
void write_records(const char* file_name) {
    FILE* file = fopen(file_name, "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    for (int i = 0; i < sizeof(records) / sizeof(records[0]); i++) {
        fprintf(file, "%s %d %f %lf %c\n", records[i].name, records[i].age, records[i].height, records[i].weight, records[i].gender);
    }

    fclose(file);
}

int main() {
    srand(time(NULL));

    // Generate some random records
    for (int i = 0; i < MAX_RECORDS; i++) {
        record_t* record = &records[i];
        record->name[0] = 'A' + (rand() % 26);
        record->age = rand() % 100;
        record->height = (double)rand() / RAND_MAX * 100.0 + 100;
        record->weight = (double)rand() / RAND_MAX * 100.0 + 100;
        record->gender = 'M' + (rand() % 2);
    }

    // Read records from a file
    read_records("records.dat");

    // Modify some records
    for (int i = 0; i < MAX_RECORDS; i++) {
        record_t* record = &records[i];
        record->age++;
        record->height += 5.0;
        record->weight += 10.0;
    }

    // Write modified records to a file
    write_records("modified_records.dat");

    return 0;
}