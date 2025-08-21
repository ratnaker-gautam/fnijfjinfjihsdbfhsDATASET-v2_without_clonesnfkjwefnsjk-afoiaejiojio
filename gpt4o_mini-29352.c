//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

void parseCSVLine(char *line, char **fields, int *fieldCount) {
    char *token;
    *fieldCount = 0;
    
    token = strtok(line, ",");
    while (token != NULL) {
        fields[(*fieldCount)++] = token;
        token = strtok(NULL, ",");
    }
}

void readCSV(const char *filename) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *fields[MAX_FIELDS];
    int fieldCount;

    file = fopen(filename, "r");
    if (file == NULL) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    printf("Reading data from %s\n", filename);
    while (fgets(line, sizeof(line), file)) {
        parseCSVLine(line, fields, &fieldCount);
        
        // Print parsed fields
        for (int i = 0; i < fieldCount; i++) {
            printf("Field %d: %s\n", i + 1, fields[i]);
        }
    }

    fclose(file);
}

__attribute__((unused)) void printUsage(const char *programName) {
    printf("Usage: %s <csv_file_path>\n", programName);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printUsage(argv[0]);
        return EXIT_FAILURE;
    }

    readCSV(argv[1]);

    return EXIT_SUCCESS;
}