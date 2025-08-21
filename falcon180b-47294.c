//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char delimiter;
    FILE *file;
    char *line;
    size_t line_length;
    size_t line_capacity;
} CSVReader;

CSVReader *CSVReader_create(FILE *file, char delimiter) {
    CSVReader *reader = malloc(sizeof(CSVReader));
    if (reader == NULL) {
        return NULL;
    }
    reader->delimiter = delimiter;
    reader->file = file;
    reader->line = malloc(MAX_LINE_LENGTH);
    if (reader->line == NULL) {
        free(reader);
        return NULL;
    }
    reader->line_length = 0;
    reader->line_capacity = MAX_LINE_LENGTH;
    return reader;
}

void CSVReader_destroy(CSVReader *reader) {
    if (reader->line!= NULL) {
        free(reader->line);
    }
    free(reader);
}

int CSVReader_next(CSVReader *reader) {
    char c;
    size_t i = 0;
    while ((c = fgetc(reader->file))!= EOF) {
        if (i >= reader->line_capacity - 1) {
            reader->line_capacity *= 2;
            reader->line = realloc(reader->line, reader->line_capacity);
            if (reader->line == NULL) {
                return -1;
            }
        }
        if (c == '\n') {
            reader->line[i] = '\0';
            return 0;
        } else if (c == reader->delimiter) {
            reader->line[i] = '\0';
            return 1;
        } else {
            reader->line[i++] = c;
        }
    }
    reader->line[i] = '\0';
    return -1;
}

char *CSVReader_get_line(CSVReader *reader) {
    return reader->line;
}

int main() {
    FILE *file = fopen("example.csv", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    CSVReader *reader = CSVReader_create(file, ',');
    if (reader == NULL) {
        printf("Error creating CSV reader.\n");
        fclose(file);
        return 1;
    }
    char *line;
    while ((line = CSVReader_get_line(reader))!= NULL) {
        printf("%s\n", line);
    }
    CSVReader_destroy(reader);
    fclose(file);
    return 0;
}