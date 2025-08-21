//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct csv_row {
    char **cells;
    size_t ncells;
} csv_row;

typedef struct csv_file {
    FILE *fp;
    char *line;
    size_t linelen;
    csv_row *rows;
    size_t nrows;
} csv_file;

csv_file *csv_open(const char *filename) {
    csv_file *csv = malloc(sizeof(csv_file));
    if (!csv) {
        return NULL;
    }

    csv->fp = fopen(filename, "r");
    if (!csv->fp) {
        free(csv);
        return NULL;
    }

    csv->line = NULL;
    csv->linelen = 0;
    csv->rows = NULL;
    csv->nrows = 0;

    return csv;
}

void csv_close(csv_file *csv) {
    if (!csv) {
        return;
    }

    if (csv->fp) {
        fclose(csv->fp);
    }

    if (csv->line) {
        free(csv->line);
    }

    if (csv->rows) {
        for (size_t i = 0; i < csv->nrows; i++) {
            if (csv->rows[i].cells) {
                for (size_t j = 0; j < csv->rows[i].ncells; j++) {
                    free(csv->rows[i].cells[j]);
                }
                free(csv->rows[i].cells);
            }
        }
        free(csv->rows);
    }

    free(csv);
}

int csv_read_row(csv_file *csv) {
    if (!csv) {
        return -1;
    }

    if (!csv->fp) {
        return -1;
    }

    if (csv->line) {
        free(csv->line);
    }
    csv->line = NULL;
    csv->linelen = 0;

    if (getline(&csv->line, &csv->linelen, csv->fp) == -1) {
        return -1;
    }

    csv_row *row = &csv->rows[csv->nrows++];
    row->cells = NULL;
    row->ncells = 0;

    char *cell = strtok(csv->line, ",");
    while (cell) {
        row->cells = realloc(row->cells, (row->ncells + 1) * sizeof(char *));
        row->cells[row->ncells++] = strdup(cell);
        cell = strtok(NULL, ",");
    }

    return 0;
}

int main(void) {
    csv_file *csv = csv_open("data.csv");
    if (!csv) {
        fprintf(stderr, "Error: could not open CSV file\n");
        return EXIT_FAILURE;
    }

    while (csv_read_row(csv) == 0) {
        csv_row *row = &csv->rows[csv->nrows - 1];
        for (size_t i = 0; i < row->ncells; i++) {
            printf("%s ", row->cells[i]);
        }
        printf("\n");
    }

    csv_close(csv);

    return EXIT_SUCCESS;
}