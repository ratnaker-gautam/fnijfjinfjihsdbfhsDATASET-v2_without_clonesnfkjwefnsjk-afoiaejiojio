//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_RECORDS 1000
#define MAX_ATTRIBUTES 5

// Structure to hold a single record
typedef struct {
    int age;
    char gender[5];
    int height;
    float weight;
} record_t;

// Function to read data from a file
record_t *read_data(const char *file_name) {
    // Open the file in read mode
    FILE *file = fopen(file_name, "r");
    if (file == NULL) {
        perror("Error opening file");
        return NULL;
    }

    // Count the number of records in the file
    long num_records = 0;
    char line[1024];
    while (fgets(line, 1024, file) != NULL) {
        num_records++;
    }

    // Allocate memory for the records
    record_t *records = calloc(num_records, sizeof(record_t));
    if (records == NULL) {
        perror("Error allocating memory");
        fclose(file);
        return NULL;
    }

    // Read the records from the file
    int i = 0;
    while (fgets(line, 1024, file) != NULL) {
        // Ignore the header line
        if (i == 0) {
            continue;
        }

        // Extract the record fields
        sscanf(line, "%d %5s %d %f", &records[i].age, records[i].gender, &records[i].height, &records[i].weight);

        // Increment the index
        i++;
    }

    // Return the records
    return records;
}

int main(int argc, char *argv[]) {
    // Check if the user provided a file name
    if (argc < 2) {
        printf("Usage: %s <file_name>\n", argv[0]);
        return 1;
    }

    // Read the data from the file
    record_t *records = read_data(argv[1]);
    if (records == NULL) {
        printf("Error reading data from %s\n", argv[1]);
        return 2;
    }

    // Print the records
    for (int i = 0; i < MAX_RECORDS; i++) {
        printf("%d %s %d %f\n", records[i].age, records[i].gender, records[i].height, records[i].weight);
    }

    // Free the memory
    free(records);

    return 0;
}