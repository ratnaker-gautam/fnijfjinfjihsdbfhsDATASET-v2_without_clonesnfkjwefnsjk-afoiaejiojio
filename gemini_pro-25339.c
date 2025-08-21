//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    size_t size;
    char *data;
} CSV_Row;

typedef struct {
    size_t rows;
    CSV_Row *data;
} CSV_Table;

CSV_Table *csv_read(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("fopen");
        return NULL;
    }

    CSV_Table *table = malloc(sizeof(CSV_Table));
    if (table == NULL) {
        perror("malloc");
        fclose(fp);
        return NULL;
    }

    table->rows = 0;
    table->data = NULL;

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        size_t len = strlen(line);
        if (line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }

        char *row_data = strdup(line);
        if (row_data == NULL) {
            perror("strdup");
            csv_free(table);
            fclose(fp);
            return NULL;
        }

        CSV_Row row = {
            .size = len,
            .data = row_data
        };

        table->rows++;
        table->data = realloc(table->data, sizeof(CSV_Row) * table->rows);
        if (table->data == NULL) {
            perror("realloc");
            csv_free(table);
            fclose(fp);
            return NULL;
        }

        table->data[table->rows - 1] = row;
    }

    fclose(fp);
    return table;
}

void csv_free(CSV_Table *table) {
    if (table == NULL) {
        return;
    }

    for (size_t i = 0; i < table->rows; i++) {
        free(table->data[i].data);
    }

    free(table->data);
    free(table);
}

int main() {
    CSV_Table *table = csv_read("data.csv");
    if (table == NULL) {
        fprintf(stderr, "Error reading CSV file\n");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < table->rows; i++) {
        printf("%s\n", table->data[i].data);
    }

    csv_free(table);
    return EXIT_SUCCESS;
}