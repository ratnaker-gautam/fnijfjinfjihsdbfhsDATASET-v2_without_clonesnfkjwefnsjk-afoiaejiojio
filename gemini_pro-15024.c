//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 32

typedef struct {
    char *fields[MAX_NUM_FIELDS];
    int num_fields;
} CSVRow;

CSVRow *CSVRow_new(void) {
    CSVRow *row = malloc(sizeof(CSVRow));
    if (row == NULL) {
        return NULL;
    }

    row->num_fields = 0;
    for (int i = 0; i < MAX_NUM_FIELDS; i++) {
        row->fields[i] = NULL;
    }

    return row;
}

void CSVRow_free(CSVRow *row) {
    for (int i = 0; i < row->num_fields; i++) {
        free(row->fields[i]);
    }

    free(row);
}

CSVRow *CSVRow_parse(char *line) {
    CSVRow *row = CSVRow_new();
    if (row == NULL) {
        return NULL;
    }

    char *field = strtok(line, ",");
    while (field != NULL) {
        row->fields[row->num_fields] = strdup(field);
        row->num_fields++;
        field = strtok(NULL, ",");
    }

    return row;
}

int main(void) {
    FILE *fp = fopen("data.csv", "r");
    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        CSVRow *row = CSVRow_parse(line);
        if (row == NULL) {
            perror("CSVRow_parse");
            fclose(fp);
            return 1;
        }

        for (int i = 0; i < row->num_fields; i++) {
            printf("%s", row->fields[i]);
            if (i < row->num_fields - 1) {
                printf(",");
            }
        }

        printf("\n");

        CSVRow_free(row);
    }

    fclose(fp);

    return 0;
}