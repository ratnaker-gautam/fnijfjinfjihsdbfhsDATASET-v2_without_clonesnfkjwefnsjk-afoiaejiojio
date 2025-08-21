//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
    size_t len;
} CSVRow;

typedef struct {
    CSVRow *rows;
    size_t num_rows;
} CSVTable;

CSVTable *csv_read(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        fprintf(stderr, "Error: could not open file '%s'\n", filename);
        return NULL;
    }

    CSVTable *table = malloc(sizeof(CSVTable));
    if (!table) {
        fprintf(stderr, "Error: could not allocate memory for table\n");
        fclose(fp);
        return NULL;
    }

    table->rows = NULL;
    table->num_rows = 0;

    char *line = NULL;
    size_t len = 0;
    ssize_t nread;
    while ((nread = getline(&line, &len, fp)) != -1) {
        CSVRow row;
        row.len = nread - 1;
        row.data = malloc(row.len + 1);
        if (!row.data) {
            fprintf(stderr, "Error: could not allocate memory for row\n");
            csv_free(table);
            fclose(fp);
            free(line);
            return NULL;
        }

        memcpy(row.data, line, row.len);
        row.data[row.len] = '\0';

        table->rows = realloc(table->rows, (table->num_rows + 1) * sizeof(CSVRow));
        if (!table->rows) {
            fprintf(stderr, "Error: could not reallocate memory for table\n");
            csv_free(table);
            fclose(fp);
            free(line);
            return NULL;
        }

        table->rows[table->num_rows++] = row;
    }

    free(line);
    fclose(fp);

    return table;
}

void csv_free(CSVTable *table) {
    if (!table) {
        return;
    }

    for (size_t i = 0; i < table->num_rows; i++) {
        free(table->rows[i].data);
    }

    free(table->rows);
    free(table);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    CSVTable *table = csv_read(argv[1]);
    if (!table) {
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < table->num_rows; i++) {
        printf("Row %lu: %s\n", i, table->rows[i].data);
    }

    csv_free(table);

    return EXIT_SUCCESS;
}