//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_CSV_COLUMNS 100
#define DELIMITER ','

typedef struct {
    char **data;
    int rows;
    int columns;
} CSVData;

CSVData *readCSV(const char *filename) {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    CSVData *csvData = NULL;
    int rows = 0;
    int columns = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return NULL;
    }

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        char *token = strtok(line, DELIMITER);
        int i = 0;

        while (token!= NULL) {
            if (i >= MAX_CSV_COLUMNS) {
                printf("Error: Too many columns in line %d\n", rows+1);
                fclose(fp);
                free(csvData);
                return NULL;
            }

            if (csvData == NULL) {
                csvData = malloc(sizeof(CSVData));
                csvData->data = malloc(MAX_CSV_COLUMNS * sizeof(char *));
                csvData->rows = 0;
                csvData->columns = 0;
            }

            if (rows == 0) {
                csvData->columns = i+1;
            }

            csvData->data[i] = strdup(token);
            token = strtok(NULL, DELIMITER);
            i++;
        }

        if (rows == 0) {
            rows = i;
        } else if (i!= csvData->columns) {
            printf("Error: Unequal number of columns in line %d\n", rows+1);
            fclose(fp);
            free(csvData);
            return NULL;
        }

        rows++;
    }

    fclose(fp);
    csvData->rows = rows;

    return csvData;
}

void printCSV(CSVData *csvData) {
    int i, j;

    for (i = 0; i < csvData->rows; i++) {
        for (j = 0; j < csvData->columns; j++) {
            printf("%s ", csvData->data[j*csvData->rows + i]);
        }
        printf("\n");
    }
}

void freeCSV(CSVData *csvData) {
    int i, j;

    for (i = 0; i < csvData->rows; i++) {
        for (j = 0; j < csvData->columns; j++) {
            free(csvData->data[j*csvData->rows + i]);
        }
    }

    free(csvData->data);
    free(csvData);
}

int main(int argc, char *argv[]) {
    CSVData *csvData = readCSV("example.csv");

    if (csvData == NULL) {
        return 1;
    }

    printCSV(csvData);

    freeCSV(csvData);

    return 0;
}