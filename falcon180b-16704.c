//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *filename;
    FILE *file;
    char delimiter;
    int num_fields;
    char **fields;
} CSVReader;

CSVReader *csv_reader_create(const char *filename, char delimiter) {
    CSVReader *reader = (CSVReader *) malloc(sizeof(CSVReader));
    if (reader == NULL) {
        printf("Error: Out of memory\n");
        return NULL;
    }

    reader->filename = strdup(filename);
    reader->file = fopen(filename, "r");
    if (reader->file == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        free(reader->filename);
        free(reader);
        return NULL;
    }

    reader->delimiter = delimiter;
    reader->num_fields = 0;
    reader->fields = NULL;

    return reader;
}

void csv_reader_destroy(CSVReader *reader) {
    if (reader == NULL) {
        return;
    }

    fclose(reader->file);
    free(reader->filename);
    free(reader->fields);
    free(reader);
}

int csv_reader_read(CSVReader *reader, int max_fields) {
    char line[MAX_LINE_LENGTH];
    char *token;
    int num_fields = 0;

    if (fgets(line, MAX_LINE_LENGTH, reader->file) == NULL) {
        return 0;
    }

    token = strtok(line, reader->delimiter);
    while (token!= NULL && num_fields < max_fields) {
        reader->fields[num_fields] = strdup(token);
        num_fields++;
        token = strtok(NULL, reader->delimiter);
    }

    if (num_fields > 0) {
        reader->num_fields = num_fields;
        return 1;
    } else {
        return 0;
    }
}

char **csv_reader_get_fields(CSVReader *reader, int *num_fields) {
    *num_fields = reader->num_fields;
    return reader->fields;
}

int main() {
    CSVReader *reader = csv_reader_create("example.csv", ',');
    if (reader == NULL) {
        return 1;
    }

    int num_fields;
    char **fields = csv_reader_get_fields(reader, &num_fields);

    for (int i = 0; i < num_fields; i++) {
        printf("%s\n", fields[i]);
    }

    csv_reader_destroy(reader);

    return 0;
}