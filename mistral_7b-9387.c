//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 50
#define MAX_FIELD_LENGTH 256

typedef struct {
    char *fields[MAX_NUM_FIELDS];
    int num_fields;
} CsvRow;

void split_line(char line[], CsvRow *row) {
    char *token = strtok(line, ",");
    int i = 0;

    while (token != NULL) {
        if (row->num_fields >= MAX_NUM_FIELDS) {
            printf("Error: too many fields in a single row\n");
            exit(EXIT_FAILURE);
        }

        row->fields[i] = token;
        i++;
        row->num_fields++;

        token = strtok(NULL, ",");
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    CsvRow row;

    file = fopen("enchanted_scroll.csv", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        if (line[0] == '#') continue; // skip comments

        split_line(line, &row);

        printf("Field count: %d\n", row.num_fields);
        for (int i = 0; i < row.num_fields; i++) {
            printf("Field %d: %s\n", i + 1, row.fields[i]);
        }
        memset(&row, 0, sizeof(row));
    }

    fclose(file);
    return EXIT_SUCCESS;
}