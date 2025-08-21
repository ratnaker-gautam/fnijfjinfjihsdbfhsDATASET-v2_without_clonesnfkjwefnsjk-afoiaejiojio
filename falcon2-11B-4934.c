//Falcon2-11B DATASET v1.0 Category: Building a CSV Reader ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <time.h>

#define MAX_LINE_LEN 100
#define MAX_RECORD_LEN 1000
#define MAX_FIELDS 20
#define MAX_FIELD_LEN 50

typedef struct {
    char *field1;
    char *field2;
    char *field3;
} Record;

typedef struct {
    char filename[MAX_LINE_LEN];
    Record *records;
    int num_records;
    int num_fields;
} CSV_reader;

void parse_line(CSV_reader *reader, char *line) {
    char *token = strtok(line, ",");

    if (token == NULL) {
        return;
    }

    reader->records = (Record *)realloc(reader->records, sizeof(Record) * (reader->num_records + 1));
    Record *new_record = &reader->records[reader->num_records++];
    strcpy(new_record->field1, token);

    token = strtok(NULL, ",");
    if (token!= NULL) {
        strcpy(new_record->field2, token);
    }

    token = strtok(NULL, ",");
    if (token!= NULL) {
        strcpy(new_record->field3, token);
    }
}

void read_file(CSV_reader *reader, char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s: %s\n", filename, strerror(errno));
        exit(1);
    }

    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        parse_line(reader, line);
    }

    fclose(fp);
}

void print_records(CSV_reader *reader) {
    for (int i = 0; i < reader->num_records; i++) {
        printf("Field 1: %s\n", reader->records[i].field1);
        printf("Field 2: %s\n", reader->records[i].field2);
        printf("Field 3: %s\n", reader->records[i].field3);
    }
}

int main() {
    CSV_reader reader;
    strcpy(reader.filename, "data.csv");
    reader.num_records = 0;
    reader.num_fields = 3;

    read_file(&reader, reader.filename);
    print_records(&reader);

    return 0;
}