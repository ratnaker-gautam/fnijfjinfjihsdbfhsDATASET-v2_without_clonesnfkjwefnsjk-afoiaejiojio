//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char **data;
    int numRows;
    int numCols;
} CSV;

CSV *readCSV(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return NULL;
    }

    char line[1024];
    int numRows = 0;
    int numCols = 0;
    while (fgets(line, sizeof(line), fp)) {
        numRows++;
        char *ptr = strtok(line, ",");
        while (ptr != NULL) {
            numCols++;
            ptr = strtok(NULL, ",");
        }
    }
    rewind(fp);

    CSV *csv = malloc(sizeof(CSV));
    csv->data = malloc(numRows * sizeof(char *));
    for (int i = 0; i < numRows; i++) {
        csv->data[i] = malloc(numCols * sizeof(char));
    }

    int row = 0;
    int col = 0;
    while (fgets(line, sizeof(line), fp)) {
        char *ptr = strtok(line, ",");
        while (ptr != NULL) {
            strcpy(csv->data[row][col], ptr);
            col++;
            ptr = strtok(NULL, ",");
        }
        row++;
        col = 0;
    }

    csv->numRows = numRows;
    csv->numCols = numCols;

    fclose(fp);

    return csv;
}

void freeCSV(CSV *csv) {
    for (int i = 0; i < csv->numRows; i++) {
        free(csv->data[i]);
    }
    free(csv->data);
    free(csv);
}

int main() {
    CSV *csv = readCSV("data.csv");
    if (csv == NULL) {
        return 1;
    }

    for (int i = 0; i < csv->numRows; i++) {
        for (int j = 0; j < csv->numCols; j++) {
            printf("%s ", csv->data[i][j]);
        }
        printf("\n");
    }

    freeCSV(csv);

    return 0;
}