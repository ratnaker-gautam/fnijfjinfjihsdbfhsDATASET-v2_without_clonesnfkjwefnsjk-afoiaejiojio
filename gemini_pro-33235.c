//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char **data;
    int num_rows;
    int num_cols;
} csv_t;

csv_t *csv_read(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    csv_t *csv = malloc(sizeof(csv_t));
    if (csv == NULL) {
        fclose(fp);
        return NULL;
    }

    csv->num_rows = 0;
    csv->num_cols = 0;
    csv->data = NULL;

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *row = strdup(line);
        if (row == NULL) {
            csv_free(csv);
            fclose(fp);
            return NULL;
        }

        char *p = row;
        int num_cols = 0;
        while (*p != '\0') {
            if (*p == ',') {
                *p = '\0';
            }
            p++;
            num_cols++;
        }

        if (csv->num_rows == 0) {
            csv->num_cols = num_cols;
            csv->data = malloc(sizeof(char *) * num_cols);
            if (csv->data == NULL) {
                csv_free(csv);
                fclose(fp);
                free(row);
                return NULL;
            }
        } else if (csv->num_cols != num_cols) {
            csv_free(csv);
            fclose(fp);
            free(row);
            return NULL;
        }

        for (int i = 0; i < num_cols; i++) {
            csv->data[i] = malloc(strlen(row) + 1);
            if (csv->data[i] == NULL) {
                csv_free(csv);
                fclose(fp);
                free(row);
                return NULL;
            }
            strcpy(csv->data[i], row);
        }

        free(row);
        csv->num_rows++;
    }

    fclose(fp);
    return csv;
}

void csv_free(csv_t *csv) {
    if (csv == NULL) {
        return;
    }

    for (int i = 0; i < csv->num_rows; i++) {
        for (int j = 0; j < csv->num_cols; j++) {
            free(csv->data[i][j]);
        }
    }

    free(csv->data);
    free(csv);
}

int main() {
    csv_t *csv = csv_read("data.csv");
    if (csv == NULL) {
        printf("Error: could not read CSV file.\n");
        return 1;
    }

    for (int i = 0; i < csv->num_rows; i++) {
        for (int j = 0; j < csv->num_cols; j++) {
            printf("%s ", csv->data[i][j]);
        }
        printf("\n");
    }

    csv_free(csv);
    return 0;
}