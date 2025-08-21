//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROW 1000
#define MAX_COL 1000

typedef struct {
    char **data;
    int rows;
    int cols;
} CSV;

CSV *csv_open(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        return NULL;
    }

    int rows = 0, cols = 0;
    char line[1024];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, ",");
        if (token == NULL) {
            printf("Error: invalid CSV format\n");
            fclose(fp);
            return NULL;
        }
        rows++;
        while ((token = strtok(NULL, ","))!= NULL) {
            cols++;
        }
    }

    rewind(fp);

    CSV *csv = malloc(sizeof(CSV));
    csv->data = malloc(rows * sizeof(char *));
    csv->rows = rows;
    csv->cols = cols;

    for (int i = 0; i < rows; i++) {
        csv->data[i] = malloc(cols * sizeof(char));
    }

    for (int i = 0; i < rows; i++) {
        fgets(line, sizeof(line), fp);
        char *token = strtok(line, ",");
        int j = 0;
        while ((token = strtok(NULL, ","))!= NULL) {
            strcpy(csv->data[i] + j, token);
            j += strlen(token) + 1;
        }
    }

    fclose(fp);
    return csv;
}

void csv_print(CSV *csv) {
    for (int i = 0; i < csv->rows; i++) {
        printf("\t");
        for (int j = 0; j < csv->cols; j++) {
            printf("%s", csv->data[i][j]);
        }
        printf("\n");
    }
}

void csv_close(CSV *csv) {
    for (int i = 0; i < csv->rows; i++) {
        free(csv->data[i]);
    }
    free(csv->data);
    free(csv);
}

int main() {
    CSV *csv = csv_open("example.csv");
    if (csv == NULL) {
        return 1;
    }

    csv_print(csv);

    csv_close(csv);

    return 0;
}