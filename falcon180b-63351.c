//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROW 1000
#define MAX_COL 1000
#define MAX_CELL_SIZE 8192

typedef struct {
    char delimiter;
    FILE *fp;
    int row_count;
    int col_count;
    char **header;
    char **data;
} CSVReader;

CSVReader *csv_open(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Failed to open file '%s'\n", filename);
        exit(1);
    }

    CSVReader *reader = (CSVReader *)malloc(sizeof(CSVReader));
    memset(reader, 0, sizeof(CSVReader));

    reader->fp = fp;
    reader->row_count = 0;
    reader->col_count = 0;

    char line[MAX_CELL_SIZE];
    if (fgets(line, MAX_CELL_SIZE, fp) == NULL) {
        fprintf(stderr, "Error: Empty file '%s'\n", filename);
        exit(1);
    }

    char *p = strchr(line, '\n');
    if (p!= NULL) {
        *p = '\0';
    }

    char *header_line = strdup(line);
    char *token = strtok(header_line, ",");
    while (token!= NULL) {
        reader->col_count++;
        token = strtok(NULL, ",");
    }
    reader->header = (char **)malloc(sizeof(char *) * reader->col_count);
    reader->data = (char **)malloc(sizeof(char *) * reader->row_count);

    rewind(fp);
    return reader;
}

int csv_read_row(CSVReader *reader) {
    char line[MAX_CELL_SIZE];
    if (fgets(line, MAX_CELL_SIZE, reader->fp) == NULL) {
        return 0;
    }

    char *p = strchr(line, '\n');
    if (p!= NULL) {
        *p = '\0';
    }

    char **data = reader->data;
    int col_count = 0;
    char *token = strtok(line, ",");
    while (token!= NULL) {
        int len = strlen(token);
        if (len > MAX_CELL_SIZE - 1) {
            fprintf(stderr, "Error: Cell too large at row %d, column %d\n", reader->row_count, col_count);
            exit(1);
        }
        data[col_count] = strdup(token);
        col_count++;
        token = strtok(NULL, ",");
    }
    reader->row_count++;
    return 1;
}

void csv_close(CSVReader *reader) {
    fclose(reader->fp);
    for (int i = 0; i < reader->col_count; i++) {
        free(reader->header[i]);
    }
    free(reader->header);

    for (int i = 0; i < reader->row_count; i++) {
        for (int j = 0; j < reader->col_count; j++) {
            free(reader->data[i][j]);
        }
        free(reader->data[i]);
    }
    free(reader->data);
    free(reader);
}

int main() {
    CSVReader *reader = csv_open("example.csv");

    while (csv_read_row(reader)) {
        // Do something with the data
    }

    csv_close(reader);

    return 0;
}