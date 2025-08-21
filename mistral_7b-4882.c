//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINES 1000
#define MAX_FIELDS 100
#define MAX_FIELD_LEN 256
#define DELIM ",;"

typedef struct {
    char fields[MAX_FIELDS][MAX_FIELD_LEN];
} CsvLine;

bool isDelimiter(char c) {
    return (strchr(DELIM, c) != NULL);
}

bool parseCsvLine(char *line, CsvLine *csvLine) {
    char *token = strtok(line, DELIM);
    int fieldIndex = 0;

    if (token == NULL) {
        return false;
    }

    strcpy(csvLine->fields[fieldIndex], token);

    while ((token = strtok(NULL, DELIM)) != NULL) {
        fieldIndex++;
        if (fieldIndex >= MAX_FIELDS) {
            return false;
        }
        strcpy(csvLine->fields[fieldIndex], token);
    }

    return true;
}

int main() {
    FILE *csvFile;
    CsvLine csvLines[MAX_LINES];
    char line[MAX_FIELD_LEN * MAX_FIELDS];
    int lineNumber = 0;

    csvFile = fopen("example.csv", "r");

    if (csvFile == NULL) {
        perror("Error opening file.");
        return 1;
    }

    while (fgets(line, sizeof(line), csvFile) != NULL) {
        if (!parseCsvLine(line, &csvLines[lineNumber])) {
            fprintf(stderr, "Invalid CSV line: %s\n", line);
            continue;
        }
        lineNumber++;

        if (lineNumber >= MAX_LINES) {
            fprintf(stderr, "Too many lines in CSV file.\n");
            fclose(csvFile);
            return 1;
        }
    }

    fclose(csvFile);

    printf("CSV file contents:\n");

    for (int i = 0; i < lineNumber; i++) {
        printf("Line %d:\n", i + 1);

        for (int j = 0; j < MAX_FIELDS && csvLines[i].fields[j][0] != '\0'; j++) {
            printf("\tField %d: %s\n", j + 1, csvLines[i].fields[j]);
        }

        printf("\n");
    }

    return 0;
}