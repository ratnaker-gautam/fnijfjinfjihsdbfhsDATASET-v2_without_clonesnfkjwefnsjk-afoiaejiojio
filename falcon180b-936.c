//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 1000

typedef struct {
    char *field_names[MAX_NUM_FIELDS];
    int num_fields;
    FILE *fp;
} CSVReader;

void initialize_csv_reader(CSVReader *csv_reader) {
    csv_reader->num_fields = 0;
    csv_reader->fp = NULL;
}

void free_csv_reader(CSVReader *csv_reader) {
    for (int i = 0; i < csv_reader->num_fields; i++) {
        free(csv_reader->field_names[i]);
    }
    csv_reader->num_fields = 0;
    csv_reader->fp = NULL;
}

void csv_read_header(CSVReader *csv_reader) {
    char line[MAX_LINE_LENGTH];
    char *token;
    int num_fields = 0;

    fgets(line, MAX_LINE_LENGTH, csv_reader->fp);
    csv_reader->field_names[num_fields++] = strdup(line);

    while (fgets(line, MAX_LINE_LENGTH, csv_reader->fp)!= NULL) {
        csv_reader->field_names[num_fields++] = strdup(line);
    }

    csv_reader->num_fields = num_fields;
}

int csv_read_row(CSVReader *csv_reader, char **row) {
    char line[MAX_LINE_LENGTH];
    char *token;
    int num_fields = 0;

    fgets(line, MAX_LINE_LENGTH, csv_reader->fp);
    token = strtok(line, ",");

    while (token!= NULL) {
        row[num_fields++] = strdup(token);
        token = strtok(NULL, ",");
    }

    if (num_fields!= csv_reader->num_fields) {
        printf("Error: Expected %d fields but got %d\n", csv_reader->num_fields, num_fields);
        return 1;
    }

    return 0;
}

int main() {
    CSVReader csv_reader;
    initialize_csv_reader(&csv_reader);

    csv_reader.fp = fopen("example.csv", "r");
    if (csv_reader.fp == NULL) {
        printf("Error: Could not open file\n");
        return 1;
    }

    csv_read_header(&csv_reader);

    char **row;
    row = (char **) malloc(csv_reader.num_fields * sizeof(char *));

    while (csv_read_row(&csv_reader, row) == 0) {
        for (int i = 0; i < csv_reader.num_fields; i++) {
            printf("%s\t", row[i]);
        }
        printf("\n");
    }

    free_csv_reader(&csv_reader);
    free(row);

    return 0;
}