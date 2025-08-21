//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define DELIMITER ","

typedef struct {
    char *filename;
    FILE *file;
    char delimiter;
} CSVReader;

CSVReader *CSVReader_create(const char *filename, char delimiter) {
    CSVReader *reader = (CSVReader *)malloc(sizeof(CSVReader));
    if (reader == NULL) {
        printf("Error: Memory allocation failed.\n");
        return NULL;
    }

    reader->filename = strdup(filename);
    reader->delimiter = delimiter;

    reader->file = fopen(filename, "r");
    if (reader->file == NULL) {
        printf("Error: Could not open file '%s'.\n", filename);
        free(reader->filename);
        free(reader);
        return NULL;
    }

    return reader;
}

void CSVReader_destroy(CSVReader *reader) {
    if (reader == NULL) {
        return;
    }

    fclose(reader->file);
    free(reader->filename);
    free(reader);
}

int CSVReader_read(CSVReader *reader, char **values) {
    char line[MAX_LINE_SIZE];
    char *token;
    int num_values = 0;

    if (fgets(line, MAX_LINE_SIZE, reader->file) == NULL) {
        return 0;
    }

    token = strtok(line, DELIMITER);
    while (token!= NULL) {
        values[num_values] = strdup(token);
        num_values++;
        token = strtok(NULL, DELIMITER);
    }

    return num_values;
}

int main() {
    CSVReader *reader = CSVReader_create("data.csv", ';');
    if (reader == NULL) {
        return 1;
    }

    char **values = (char **)malloc(sizeof(char *) * 100);
    if (values == NULL) {
        printf("Error: Memory allocation failed.\n");
        CSVReader_destroy(reader);
        return 1;
    }

    int num_values;
    while ((num_values = CSVReader_read(reader, values)) > 0) {
        for (int i = 0; i < num_values; i++) {
            printf("%s\n", values[i]);
        }
    }

    free(values);
    CSVReader_destroy(reader);

    return 0;
}