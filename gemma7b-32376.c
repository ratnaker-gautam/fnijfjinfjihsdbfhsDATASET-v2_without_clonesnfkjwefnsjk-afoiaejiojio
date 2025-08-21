//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100

typedef struct CSVReader {
    FILE* file;
    char** data;
    int lines;
    int columns;
} CSVReader;

CSVReader* CSVReader_create(char* filename) {
    CSVReader* reader = malloc(sizeof(CSVReader));
    reader->file = fopen(filename, "r");
    reader->data = NULL;
    reader->lines = 0;
    reader->columns = 0;

    return reader;
}

void CSVReader_destroy(CSVReader* reader) {
    fclose(reader->file);
    free(reader->data);
    free(reader);
}

void CSVReader_read(CSVReader* reader) {
    reader->lines++;
    reader->data = realloc(reader->data, reader->lines * MAX_LINES);
    reader->data[reader->lines - 1] = malloc(reader->columns * MAX_LINES);

    char line[MAX_LINES];
    fgets(line, MAX_LINES, reader->file);
    char* token = strtok(line, ",");

    reader->columns = 0;
    while (token) {
        reader->columns++;
        reader->data[reader->lines - 1][reader->columns - 1] = strdup(token);
        token = strtok(NULL, ",");
    }
}

int main() {
    CSVReader* reader = CSVReader_create("data.csv");
    CSVReader_read(reader);
    CSVReader_read(reader);

    for (int i = 0; i < reader->lines; i++) {
        for (int j = 0; j < reader->columns; j++) {
            printf("%s ", reader->data[i][j]);
        }
        printf("\n");
    }

    CSVReader_destroy(reader);

    return 0;
}