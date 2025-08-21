//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 10

typedef struct {
    char *fields[MAX_NUM_FIELDS];
    int num_fields;
} CSVRow;

typedef struct {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int line_num;
    CSVRow *row;
} CSVReader;

CSVReader *csv_reader_new(FILE *fp) {
    CSVReader *reader = malloc(sizeof(CSVReader));
    reader->fp = fp;
    reader->line_num = 0;
    reader->row = NULL;
    return reader;
}

void csv_reader_free(CSVReader *reader) {
    if (reader->row != NULL) {
        for (int i = 0; i < reader->row->num_fields; i++) {
            free(reader->row->fields[i]);
        }
        free(reader->row);
    }
    free(reader);
}

int csv_reader_read_line(CSVReader *reader) {
    if (fgets(reader->line, MAX_LINE_LENGTH, reader->fp) == NULL) {
        return -1;
    }
    reader->line_num++;
    return 0;
}

CSVRow *csv_reader_parse_line(CSVReader *reader) {
    char *line = reader->line;
    char *field;
    int num_fields = 0;

    if (reader->row == NULL) {
        reader->row = malloc(sizeof(CSVRow));
        reader->row->num_fields = 0;
    } else {
        for (int i = 0; i < reader->row->num_fields; i++) {
            free(reader->row->fields[i]);
        }
        reader->row->num_fields = 0;
    }

    while ((field = strtok(line, ",")) != NULL) {
        line = NULL;
        reader->row->fields[reader->row->num_fields++] = strdup(field);
    }

    return reader->row;
}

void csv_reader_print_row(CSVReader *reader) {
    CSVRow *row = reader->row;
    printf("Line %d: ", reader->line_num);
    for (int i = 0; i < row->num_fields; i++) {
        printf("%s", row->fields[i]);
        if (i < row->num_fields - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

int main() {
    FILE *fp = fopen("data.csv", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    CSVReader *reader = csv_reader_new(fp);
    while (csv_reader_read_line(reader) == 0) {
        CSVRow *row = csv_reader_parse_line(reader);
        csv_reader_print_row(reader);
    }

    csv_reader_free(reader);
    fclose(fp);

    return EXIT_SUCCESS;
}