//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

// Function to read CSV file
void read_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "The world has ended - cannot find the file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int line_count = 0;

    // Read through the file line by line
    while (fgets(line, sizeof(line), file)) {
        // Remove newline characters
        line[strcspn(line, "\n")] = 0;

        char *fields[MAX_FIELDS];
        int field_count = 0;

        // Tokenize the line into fields
        char *token = strtok(line, ",");
        while (token != NULL && field_count < MAX_FIELDS) {
            fields[field_count++] = strdup(token);
            token = strtok(NULL, ",");
        }

        // Simulating a post-apocalyptic scenario
        printf("Line %d: [", ++line_count);
        for (int i = 0; i < field_count; i++) {
            printf(" %s%s", fields[i], (i < field_count - 1) ? ", " : "");
            free(fields[i]); // Freeing allocated memory
        }
        printf(" ]\n");
    }

    fclose(file);
}

// Function to find survivors in the CSV
void find_survivors(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "We are lost - cannot find the survivors' report: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int survivor_count = 0;

    while (fgets(line, sizeof(line), file)) {
        char *name = strtok(line, ",");
        char *status = strtok(NULL, ",");
        
        if (status != NULL && strcmp(status, "alive") == 0) {
            printf("Survivor: %s is still breathing...\n", name);
            survivor_count++;
        }
    }

    if (survivor_count == 0) {
        printf("No survivors left in the wasteland.\n");
    } else {
        printf("Total survivors: %d\n", survivor_count);
    }

    fclose(file);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "In the ashes of civilization, please provide the CSV file path as an argument.\n");
        return EXIT_FAILURE;
    }

    const char *csv_filename = argv[1];

    // Read the CSV file
    read_csv(csv_filename);
    // Find and report survivors
    find_survivors(csv_filename);

    return EXIT_SUCCESS;
}