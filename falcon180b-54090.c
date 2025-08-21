//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000
#define MAX_CELL_SIZE 1000

typedef struct {
    int num_rows;
    int num_cols;
    char delimiter;
    char **data;
} CSV;

CSV *csv_create(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    char line[MAX_CELL_SIZE];
    char *data = NULL;
    int num_rows = 0;
    int num_cols = 0;
    char delimiter = ',';

    while (fgets(line, MAX_CELL_SIZE, file)!= NULL) {
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }

        int i = 0;
        char *token = strtok(line, &delimiter);
        while (token!= NULL) {
            if (i >= num_cols) {
                num_cols++;
            }

            if (data == NULL) {
                data = malloc(num_rows * num_cols * sizeof(char *));
                for (int j = 0; j < num_rows; j++) {
                    data[j * num_cols] = NULL;
                }
            } else {
                data = realloc(data, num_rows * num_cols * sizeof(char *));
            }

            if (data[i * num_rows] == NULL) {
                data[i * num_rows] = malloc(len + 1);
            } else {
                data[i * num_rows] = realloc(data[i * num_rows], len + 1);
            }

            strcpy(data[i * num_rows], token);

            i++;
            token = strtok(NULL, &delimiter);
        }

        num_rows++;
    }

    fclose(file);

    CSV *csv = malloc(sizeof(CSV));
    csv->num_rows = num_rows;
    csv->num_cols = num_cols;
    csv->delimiter = delimiter;
    csv->data = data;

    return csv;
}

void csv_destroy(CSV *csv) {
    for (int i = 0; i < csv->num_rows; i++) {
        for (int j = 0; j < csv->num_cols; j++) {
            free(csv->data[i * csv->num_cols + j]);
        }
    }

    free(csv->data);
    free(csv);
}

void csv_print(CSV *csv) {
    for (int i = 0; i < csv->num_rows; i++) {
        for (int j = 0; j < csv->num_cols; j++) {
            printf("%s", csv->data[i * csv->num_cols + j]);

            if (j < csv->num_cols - 1) {
                printf(",");
            }
        }

        printf("\n");
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    CSV *csv = csv_create(argv[1]);
    csv_print(csv);
    csv_destroy(csv);

    return 0;
}