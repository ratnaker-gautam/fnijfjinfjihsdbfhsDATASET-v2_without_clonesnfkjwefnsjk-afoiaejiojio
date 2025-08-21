//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

void parseCSVLine(char *line, char **fields, int *numFields) {
    *numFields = 0;
    char *token = strtok(line, ",");
    while (token != NULL && *numFields < MAX_FIELDS) {
        fields[(*numFields)++] = token;
        token = strtok(NULL, ",");
    }
}

void displayCSVData(char **fields, int numFields) {
    printf("Parsed CSV Data:\n");
    for (int i = 0; i < numFields; i++) {
        printf("Field %d: %s\n", i + 1, fields[i]);
    }
}

void readCSVFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Hell no! Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }
    
    char line[MAX_LINE_LENGTH];
    char *fields[MAX_FIELDS];
    int numFields;

    printf("Initiating a thrilling CSV reading adventure...\n");

    while (fgets(line, sizeof(line), file)) {
        printf("Oh, we've got a new line to process: %s", line);
        parseCSVLine(line, fields, &numFields);
        displayCSVData(fields, numFields);
    }

    if (feof(file)) {
        printf("We reached the end of the file without crashing!\n");
    } else {
        printf("An unexpected error occurred while reading the file!\n");
    }

    fclose(file);
    printf("Well, that was a wild ride! Closed the file successfully.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "What?! You must provide a CSV filename as an argument!\n");
        exit(EXIT_FAILURE);
    }

    const char *csvFile = argv[1];
    printf("Prepare yourself! Attempting to read the file: %s...\n", csvFile);
    
    readCSVFile(csvFile);
    
    return 0;
}