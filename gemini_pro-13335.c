//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 32

typedef struct {
    char *fields[MAX_FIELDS];
    int num_fields;
} CSVRow;

CSVRow *read_csv_row(FILE *fp) {
    char line[MAX_LINE_LENGTH];
    char *field;
    CSVRow *row = malloc(sizeof(CSVRow));

    if (!row) {
        return NULL;
    }

    row->num_fields = 0;

    if (fgets(line, MAX_LINE_LENGTH, fp) == NULL) {
        free(row);
        return NULL;
    }

    field = strtok(line, ",");
    while (field) {
        if (row->num_fields >= MAX_FIELDS) {
            fprintf(stderr, "Too many fields in CSV row\n");
            free(row);
            return NULL;
        }

        row->fields[row->num_fields++] = strdup(field);
        field = strtok(NULL, ",");
    }

    return row;
}

void free_csv_row(CSVRow *row) {
    int i;

    for (i = 0; i < row->num_fields; i++) {
        free(row->fields[i]);
    }

    free(row);
}

int main(int argc, char *argv[]) {
    FILE *fp;
    CSVRow *row;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    fp = fopen(argv[1], "r");
    if (!fp) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    while ((row = read_csv_row(fp)) != NULL) {
        int i;

        for (i = 0; i < row->num_fields; i++) {
            printf("%s", row->fields[i]);
            if (i < row->num_fields - 1) {
                putchar(',');
            }
        }

        putchar('\n');
        free_csv_row(row);
    }

    fclose(fp);
    return EXIT_SUCCESS;
}