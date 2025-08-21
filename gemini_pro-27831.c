//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 10

typedef struct {
    char *fields[MAX_NUM_FIELDS];
    int num_fields;
} CSVRow;

CSVRow *csv_read_row(FILE *fp) {
    char line[MAX_LINE_LENGTH];
    CSVRow *row = malloc(sizeof(CSVRow));
    if (row == NULL) {
        return NULL;
    }
    row->num_fields = 0;
    if (fgets(line, MAX_LINE_LENGTH, fp) == NULL) {
        free(row);
        return NULL;
    }
    char *field = strtok(line, ",");
    while (field != NULL) {
        row->fields[row->num_fields] = strdup(field);
        if (row->fields[row->num_fields] == NULL) {
            for (int i = 0; i < row->num_fields; i++) {
                free(row->fields[i]);
            }
            free(row);
            return NULL;
        }
        row->num_fields++;
        field = strtok(NULL, ",");
    }
    return row;
}

void csv_free_row(CSVRow *row) {
    for (int i = 0; i < row->num_fields; i++) {
        free(row->fields[i]);
    }
    free(row);
}

int main() {
    FILE *fp = fopen("data.csv", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }
    CSVRow *row;
    while ((row = csv_read_row(fp)) != NULL) {
        for (int i = 0; i < row->num_fields; i++) {
            printf("%s ", row->fields[i]);
        }
        printf("\n");
        csv_free_row(row);
    }
    fclose(fp);
    return EXIT_SUCCESS;
}