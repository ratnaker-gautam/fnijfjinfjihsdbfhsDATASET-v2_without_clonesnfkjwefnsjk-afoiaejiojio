//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
    size_t len;
} CSVRow;

typedef struct {
    CSVRow *rows;
    size_t rows_len;
    size_t rows_cap;
} CSVFile;

CSVFile *csv_file_new() {
    CSVFile *file = malloc(sizeof(CSVFile));
    if (!file) {
        return NULL;
    }

    file->rows = NULL;
    file->rows_len = 0;
    file->rows_cap = 0;

    return file;
}

void csv_file_free(CSVFile *file) {
    if (!file) {
        return;
    }

    for (size_t i = 0; i < file->rows_len; i++) {
        free(file->rows[i].data);
    }

    free(file->rows);
    free(file);
}

int csv_file_load(CSVFile *file, const char *filename) {
    if (!file) {
        return -1;
    }

    FILE *fp = fopen(filename, "r");
    if (!fp) {
        return -1;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fp)) {
        char *line = strdup(buffer);
        if (!line) {
            fclose(fp);
            return -1;
        }

        size_t len = strlen(line);
        CSVRow row = {line, len};

        csv_file_add_row(file, row);
    }

    fclose(fp);

    return 0;
}

void csv_file_add_row(CSVFile *file, CSVRow row) {
    if (!file) {
        return;
    }

    if (file->rows_len == file->rows_cap) {
        size_t new_cap = file->rows_cap * 2;
        if (!new_cap) {
            new_cap = 16;
        }

        CSVRow *new_rows = realloc(file->rows, new_cap * sizeof(CSVRow));
        if (!new_rows) {
            return;
        }

        file->rows = new_rows;
        file->rows_cap = new_cap;
    }

    file->rows[file->rows_len++] = row;
}

void csv_file_print(CSVFile *file) {
    if (!file) {
        return;
    }

    for (size_t i = 0; i < file->rows_len; i++) {
        printf("%s\n", file->rows[i].data);
    }
}

int main() {
    CSVFile *file = csv_file_new();
    if (!file) {
        return -1;
    }

    if (csv_file_load(file, "data.csv") != 0) {
        csv_file_free(file);
        return -1;
    }

    csv_file_print(file);

    csv_file_free(file);

    return 0;
}