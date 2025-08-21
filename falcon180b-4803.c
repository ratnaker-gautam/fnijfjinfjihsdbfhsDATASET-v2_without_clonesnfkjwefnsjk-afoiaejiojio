//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int num_cols;
    int num_rows;
    char **data;
} csv_t;

csv_t *csv_read(char *filename) {
    FILE *fp;
    char line[1024];
    char delim;
    int num_cols = 0;
    int num_rows = 0;
    csv_t *csv = NULL;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (num_cols == 0) {
            char *token = strtok(line, ",");
            while (token!= NULL) {
                num_cols++;
                token = strtok(NULL, ",");
            }
        }
        num_rows++;
    }

    csv = malloc(sizeof(csv_t));
    csv->num_cols = num_cols;
    csv->num_rows = num_rows;
    csv->data = malloc(num_rows * sizeof(char *));

    rewind(fp);
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char **row = csv->data + num_rows - 1;
        char *token = strtok(line, ",");
        while (token!= NULL) {
            *row = strdup(token);
            row--;
            token = strtok(NULL, ",");
        }
    }

    fclose(fp);
    return csv;
}

void csv_print(csv_t *csv) {
    int i, j;

    for (i = 0; i < csv->num_rows; i++) {
        for (j = 0; j < csv->num_cols; j++) {
            printf("%s\t", csv->data[i * csv->num_cols + j]);
        }
        printf("\n");
    }
}

void csv_free(csv_t *csv) {
    int i, j;

    for (i = 0; i < csv->num_rows; i++) {
        for (j = 0; j < csv->num_cols; j++) {
            free(csv->data[i * csv->num_cols + j]);
        }
    }
    free(csv->data);
    free(csv);
}

int main() {
    csv_t *csv = csv_read("example.csv");
    csv_print(csv);
    csv_free(csv);
    return 0;
}