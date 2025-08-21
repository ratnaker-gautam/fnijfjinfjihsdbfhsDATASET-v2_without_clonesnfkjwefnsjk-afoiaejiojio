//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <rpc/rpc.h>

#define SERVER_NAME "localhost"
#define PROCEDURE_NAME "readCSV"
#define CSV_FILE_NAME "data.csv"

typedef struct CSVReader {
    char **data;
    int rows;
    int cols;
} CSVReader;

CSVReader *readCSV(char *fileName) {
    CSVReader *reader = malloc(sizeof(CSVReader));
    reader->data = NULL;
    reader->rows = 0;
    reader->cols = 0;

    FILE *fp = fopen(fileName, "r");
    if (fp == NULL) {
        return NULL;
    }

    char line[1024];
    while (fgets(line, 1024, fp) != NULL) {
        reader->rows++;
    }

    rewind(fp);

    reader->data = malloc(reader->rows * sizeof(char *));
    for (int i = 0; i < reader->rows; i++) {
        reader->data[i] = malloc(reader->cols * sizeof(char));
    }

    int i = 0;
    while (fgets(line, 1024, fp) != NULL) {
        char *fields = strtok(line, ",");
        while (fields) {
            reader->data[i][0] = strdup(fields);
            fields = strtok(NULL, ",");
            reader->cols++;
        }
        i++;
    }

    fclose(fp);

    return reader;
}

int main() {
    CSVReader *reader = readCSV(CSV_FILE_NAME);

    if (reader) {
        printf("Number of rows: %d\n", reader->rows);
        printf("Number of columns: %d\n", reader->cols);
        for (int i = 0; i < reader->rows; i++) {
            for (int j = 0; j < reader->cols; j++) {
                printf("%s ", reader->data[i][j]);
            }
            printf("\n");
        }

        free(reader->data);
        free(reader);
    }

    return 0;
}