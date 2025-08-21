//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLUMNS 1024
#define MAX_ROWS 1024

typedef struct {
    int num_rows;
    int num_cols;
    char *data[MAX_ROWS][MAX_COLUMNS];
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

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *p = line;
        int col = 0;
        while (*p != '\0') {
            if (*p == ',') {
                csv->data[csv->num_rows][col] = '\0';
                col++;
            } else {
                csv->data[csv->num_rows][col] = p;
            }
            p++;
        }
        csv->data[csv->num_rows][col] = '\0';
        csv->num_cols = col + 1;
        csv->num_rows++;
    }

    fclose(fp);

    return csv;
}

void csv_free(csv_t *csv) {
    for (int i = 0; i < csv->num_rows; i++) {
        for (int j = 0; j < csv->num_cols; j++) {
            free(csv->data[i][j]);
        }
    }

    free(csv);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    csv_t *csv = csv_read(argv[1]);
    if (csv == NULL) {
        printf("Error: could not read CSV file\n");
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