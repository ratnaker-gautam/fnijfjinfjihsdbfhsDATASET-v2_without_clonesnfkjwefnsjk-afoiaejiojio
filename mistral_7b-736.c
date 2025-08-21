//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 100
#define MAX_COLUMNS 50
#define LINE_LENGTH 4096

typedef struct {
    char **data;
    size_t rows;
    size_t cols;
} csv_table;

csv_table *csv_read_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    csv_table *table = NULL;
    size_t rows = 0, cols = 0;
    size_t capacity = 0;
    char line[LINE_LENGTH];
    char **data = NULL;
    char *token = NULL;
    size_t token_length = 0;

    if (file == NULL) {
        fprintf(stderr, "Failed to open file: %s\n", filename);
        return NULL;
    }

    while (getline(&line, LINE_LENGTH, file) > 0) {
        ++rows;
        token = strtok(line, ",");
        cols = 0;

        capacity = (rows > capacity) ? (rows * (cols + 1)) : capacity;
        data = realloc(data, capacity * sizeof(char *));

        while (token != NULL) {
            data[cols] = strdup(token);
            ++cols;
            token = strtok(NULL, ",");
        }
        ++cols;
    }

    fclose(file);

    if (rows > 0) {
        table = malloc(sizeof(csv_table));
        table->data = data;
        table->rows = rows;
        table->cols = cols;
    }

    return table;
}

void csv_print_table(const csv_table *table) {
    if (table == NULL) {
        fprintf(stderr, "Table is empty.\n");
        return;
    }

    for (size_t i = 0; i < table->rows; ++i) {
        for (size_t j = 0; j < table->cols; ++j) {
            printf("%s%s", j > 0 ? "," : "", table->data[i][j]);
        }
        printf("\n");
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        return 1;
    }

    csv_table *table = csv_read_file(argv[1]);

    if (table != NULL) {
        printf("Read %zu rows and %zu columns from file: %s\n", table->rows, table->cols, argv[1]);
        csv_print_table(table);
        csv_free(&table);
    }

    return 0;
}

void csv_free(csv_table **table_ptr) {
    csv_table *table = *table_ptr;
    size_t i;

    if (table == NULL) {
        return;
    }

    for (i = 0; i < table->rows; ++i) {
        free(table->data[i]);
    }

    free(table->data);
    free(table);

    *table_ptr = NULL;
}