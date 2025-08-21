//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FIELD 100
#define BUFFER_SIZE 4096

typedef struct {
    char *field[MAX_FIELD];
    int field_count;
} CsvRow;

void csv_parse_line(char *line, CsvRow *row) {
    char *token = strtok(line, ",");
    int field_index = 0;

    while (token != NULL) {
        if (row->field_count >= MAX_FIELD) {
            fprintf(stderr, "Too many fields in a row\n");
            return;
        }

        row->field[field_index] = token;
        row->field_count++;

        token = strtok(NULL, ",");
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char buffer[BUFFER_SIZE];
    CsvRow row;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv-file>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
        csv_parse_line(buffer, &row);
        for (int i = 0; i < row.field_count; i++) {
            printf("%s %s\n", row.field[i], (i == row.field_count - 1) ? "" : ",");
        }
        row.field_count = 0;
    }

    fclose(file);

    return 0;
}