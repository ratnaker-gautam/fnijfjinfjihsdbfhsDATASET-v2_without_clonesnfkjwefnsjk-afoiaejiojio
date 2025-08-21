//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100

typedef struct CSVReader {
    char **data;
    int numLines;
    int numCols;
    FILE *fp;
} CSVReader;

CSVReader *createCSVReader(char *filename) {
    CSVReader *reader = malloc(sizeof(CSVReader));
    reader->data = NULL;
    reader->numLines = 0;
    reader->numCols = 0;
    reader->fp = fopen(filename, "r");
    return reader;
}

void readCSV(CSVReader *reader) {
    char line[MAX_LINES];
    char *ptr, *comma;
    int i, j;

    reader->numLines++;

    if (reader->data == NULL) {
        reader->data = malloc(reader->numLines * MAX_LINES * sizeof(char *));
    }

    getline(reader->fp, line, MAX_LINES);

    comma = strchr(line, ',');
    ptr = strtok(line, ",");

    reader->numCols = 0;
    while (ptr) {
        reader->numCols++;
        reader->data[reader->numLines - 1] = malloc(MAX_LINES * sizeof(char *));
        strcpy(reader->data[reader->numLines - 1], ptr);
        ptr = strtok(NULL, ",");
    }
}

void destroyCSVReader(CSVReader *reader) {
    free(reader->data);
    fclose(reader->fp);
    free(reader);
}

int main() {
    CSVReader *reader = createCSVReader("data.csv");
    readCSV(reader);
    destroyCSVReader(reader);

    return 0;
}