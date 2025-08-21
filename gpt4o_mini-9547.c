//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

// Function prototypes
void readCSV(const char *filename);
void parseLine(char *line, char **fields);
void freeFields(char **fields, int fieldCount);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    readCSV(argv[1]);

    return EXIT_SUCCESS;
}

// Function to read CSV file
void readCSV(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        char *fields[MAX_FIELDS];
        parseLine(line, fields);

        // Print the parsed fields
        for (int i = 0; fields[i] != NULL; i++) {
            printf("Field %d: %s\n", i + 1, fields[i]);
        }
        printf("--------------------\n");

        freeFields(fields, MAX_FIELDS);
    }

    fclose(file);
}

// Function to parse a single line of CSV
void parseLine(char *line, char **fields) {
    char *token = strtok(line, ",");
    int index = 0;

    while (token != NULL && index < MAX_FIELDS - 1) {
        fields[index] = malloc(strlen(token) + 1);
        if (fields[index] == NULL) {
            perror("Failed to allocate memory");
            exit(EXIT_FAILURE);
        }
        strcpy(fields[index], token);
        token = strtok(NULL, ",");
        index++;
    }
    fields[index] = NULL; // Null-terminate the field array
}

// Function to free allocated memory for fields
void freeFields(char **fields, int fieldCount) {
    for (int i = 0; i < fieldCount; i++) {
        free(fields[i]);
    }
}