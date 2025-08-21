//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char **data;
    int rows;
    int cols;
} CSV;

CSV *csv_open(const char *filename) {
    FILE *fp = fopen(filename, "r");
    CSV *csv = NULL;
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    if (fp == NULL) {
        fprintf(stderr, "Error: failed to open file %s\n", filename);
        return NULL;
    }

    csv = malloc(sizeof(CSV));
    if (csv == NULL) {
        fprintf(stderr, "Error: failed to allocate memory\n");
        fclose(fp);
        return NULL;
    }

    csv->data = NULL;
    csv->rows = 0;
    csv->cols = 0;

    while ((read = getline(&line, &len, fp))!= -1) {
        char *token = strtok(line, ",");
        int cols = 0;

        if (csv->data == NULL) {
            csv->cols = 0;

            while (token!= NULL) {
                csv->cols++;
                token = strtok(NULL, ",");
            }

            csv->data = malloc(sizeof(char *) * csv->cols);
            if (csv->data == NULL) {
                fprintf(stderr, "Error: failed to allocate memory\n");
                free(csv);
                fclose(fp);
                return NULL;
            }
        } else if (csv->cols!= cols) {
            fprintf(stderr, "Error: inconsistent number of columns\n");
            free(csv->data);
            free(csv);
            fclose(fp);
            return NULL;
        }

        for (int i = 0; i < csv->cols; i++) {
            csv->data[i] = strdup(token);
            token = strtok(NULL, ",");
        }

        csv->rows++;
    }

    fclose(fp);
    return csv;
}

void csv_print(CSV *csv) {
    for (int i = 0; i < csv->rows; i++) {
        for (int j = 0; j < csv->cols; j++) {
            printf("%s ", csv->data[j]);
        }
        printf("\n");
    }
}

void csv_close(CSV *csv) {
    for (int i = 0; i < csv->cols; i++) {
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