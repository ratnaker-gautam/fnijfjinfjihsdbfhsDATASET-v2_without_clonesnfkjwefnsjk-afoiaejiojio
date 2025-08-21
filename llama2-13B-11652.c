//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_RECORDS 1000
#define MAX_FIELDS 5

// Structure to hold a single record
typedef struct {
    char name[50];
    int age;
    float income;
    char gender[10];
} record_t;

// Function to generate random data
void generate_data(record_t *records, int num_records) {
    srand(time(NULL));
    for (int i = 0; i < num_records; i++) {
        records[i].name[0] = 'A' + (rand() % 26);
        records[i].age = rand() % 100;
        records[i].income = (float)rand() / RAND_MAX * 100000;
        records[i].gender[0] = 'M' + (rand() % 2);
    }
}

// Function to read and write data to a database
void read_write_db(record_t *records, int num_records, char *db_file) {
    // Open the database file in read/write mode
    FILE *db_file_ptr = fopen(db_file, "r+");
    if (db_file_ptr == NULL) {
        printf("Error opening database file %s\n", db_file);
        return;
    }

    // Read data from the database
    for (int i = 0; i < num_records; i++) {
        fread(&records[i], sizeof(record_t), 1, db_file_ptr);
    }

    // Write data to the database
    for (int i = 0; i < num_records; i++) {
        fwrite(&records[i], sizeof(record_t), 1, db_file_ptr);
    }

    // Close the database file
    fclose(db_file_ptr);
}

int main() {
    // Create an array of records
    record_t records[MAX_RECORDS];

    // Generate some random data
    generate_data(records, MAX_RECORDS);

    // Open the database file in read/write mode
    char db_file[] = "example_db.dat";
    read_write_db(records, MAX_RECORDS, db_file);

    return 0;
}