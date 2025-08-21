//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COLUMNS 100
#define MAX_LINE_LENGTH 1024
#define MAX_FIELD_LENGTH 256

typedef struct {
    char *columns[MAX_COLUMNS];
} CsvRow;

int read_csv(FILE *file, CsvRow *row) {
    char line[MAX_LINE_LENGTH];
    char *token = NULL;
    int column_index = 0;
    int field_index = 0;

    if (fgets(line, sizeof(line), file) == NULL) {
        return 0;
    }

    token = strtok(line, ",");
    while (token != NULL) {
        if (column_index >= MAX_COLUMNS) {
            fprintf(stderr, "Too many columns in a row\n");
            return 1;
        }

        if ((row->columns[column_index] = malloc(strlen(token) + 1)) == NULL) {
            fprintf(stderr, "Out of memory\n");
            for (int i = 0; i < column_index; i++) {
                free(row->columns[i]);
            }
            return 1;
        }

        strcpy(row->columns[column_index], token);

        token = strtok(NULL, ",");
        field_index = 0;
        column_index++;
    }

    return column_index;
}

void free_row(CsvRow *row) {
    for (int i = 0; i < MAX_COLUMNS; i++) {
        free(row->columns[i]);
    }
}

int main() {
    FILE *file;
    CsvRow row;
    int num_columns;

    file = fopen("example.csv", "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file\n");
        return 1;
    }

    while (read_csv(file, &row) > 0) {
        num_columns = read_csv(file, &row);
        printf("Row with %d columns:\n", num_columns);
        for (int i = 0; i < num_columns; i++) {
            printf("%s ", row.columns[i]);
        }
        printf("\n");
        free_row(&row);
    }

    fclose(file);

    return 0;
}