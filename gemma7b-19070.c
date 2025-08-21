//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_ROWS 100
#define MAX_COLS 20

typedef struct CSV_Reader {
    FILE* file;
    char** data;
    int rows;
    int cols;
} CSV_Reader;

CSV_Reader* csv_reader_init(char* filename) {
    CSV_Reader* reader = malloc(sizeof(CSV_Reader));
    reader->file = fopen(filename, "r");
    reader->data = NULL;
    reader->rows = 0;
    reader->cols = 0;

    return reader;
}

void csv_reader_read(CSV_Reader* reader) {
    char line[MAX_ROWS][MAX_COLS];
    char* ptr = NULL;
    int i, j, k = 0;

    while (fgets(line[k], MAX_COLS, reader->file) != NULL) {
        k++;
    }

    reader->rows = k;
    reader->data = malloc(sizeof(char*) * reader->rows);

    for (i = 0; i < reader->rows; i++) {
        reader->data[i] = malloc(sizeof(char) * reader->cols);

        for (j = 0; (ptr = strchr(line[i], ',')) != NULL; j++) {
            reader->data[i][j] = ptr - line[i] + 1;
        }
    }
}

void csv_reader_finalize(CSV_Reader* reader) {
    int i, j;

    for (i = 0; i < reader->rows; i++) {
        free(reader->data[i]);
    }

    free(reader->data);
    fclose(reader->file);
    free(reader);
}

int main() {
    CSV_Reader* reader = csv_reader_init("example.csv");
    csv_reader_read(reader);
    csv_reader_finalize(reader);

    return 0;
}