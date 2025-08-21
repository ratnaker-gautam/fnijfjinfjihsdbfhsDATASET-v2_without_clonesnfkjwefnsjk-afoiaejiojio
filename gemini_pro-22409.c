//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: energetic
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

    char line[1024];
    int num_rows = 0;
    int num_cols = 0;
    while (fgets(line, sizeof(line), fp)) {
        num_rows++;
        char *p = line;
        while (*p != '\0') {
            if (*p == ',') {
                num_cols++;
            }
            p++;
        }
    }

    csv_t *csv = malloc(sizeof(csv_t));
    if (csv == NULL) {
        fclose(fp);
        return NULL;
    }

    csv->data = malloc(sizeof(char *) * num_rows);
    if (csv->data == NULL) {
        fclose(fp);
        free(csv);
        return NULL;
    }

    rewind(fp);
    int row = 0;
    while (fgets(line, sizeof(line), fp)) {
        char *p = line;
        int col = 0;
        while (*p != '\0') {
            if (*p == ',') {
                *p = '\0';
            } else if (col == 0) {
                csv->data[row] = strdup(p);
            } else {
                csv->data[row] = realloc(csv->data[row], strlen(csv->data[row]) + strlen(p) + 1);
                strcat(csv->data[row], ",");
                strcat(csv->data[row], p);
            }
            col++;
            p++;
        }
        row++;
    }

    fclose(fp);

    csv->num_rows = num_rows;
    csv->num_cols = num_cols;

    return csv;
}

void csv_free(csv_t *csv) {
    for (int i = 0; i < csv->num_rows; i++) {
        free(csv->data[i]);
    }
    free(csv->data);
    free(csv);
}

int main() {
    csv_t *csv = csv_read("data.csv");
    if (csv == NULL) {
        printf("Error reading CSV file.\n");
        return 1;
    }

    printf("CSV data:\n");
    for (int i = 0; i < csv->num_rows; i++) {
        printf("%s\n", csv->data[i]);
    }

    csv_free(csv);

    return 0;
}