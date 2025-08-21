//Code Llama-13B DATASET v1.0 Category: Building a CSV Reader ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 10

typedef struct {
    char *data[MAX_COLUMNS];
    int column_count;
} csv_row_t;

void csv_row_init(csv_row_t *row) {
    row->column_count = 0;
    for (int i = 0; i < MAX_COLUMNS; i++) {
        row->data[i] = NULL;
    }
}

void csv_row_free(csv_row_t *row) {
    for (int i = 0; i < row->column_count; i++) {
        free(row->data[i]);
    }
}

int csv_row_read(csv_row_t *row, FILE *file) {
    char line[MAX_LINE_LENGTH];
    if (fgets(line, sizeof(line), file) == NULL) {
        return 0;
    }

    row->column_count = 0;
    char *token = strtok(line, ",");
    while (token != NULL && row->column_count < MAX_COLUMNS) {
        row->data[row->column_count++] = strdup(token);
        token = strtok(NULL, ",");
    }

    return 1;
}

int main(int argc, char *argv[]) {
    csv_row_t row;
    csv_row_init(&row);

    FILE *file = fopen("example.csv", "r");
    if (file == NULL) {
        fprintf(stderr, "Failed to open file\n");
        return 1;
    }

    while (csv_row_read(&row, file)) {
        for (int i = 0; i < row.column_count; i++) {
            printf("%s\n", row.data[i]);
        }
    }

    csv_row_free(&row);
    fclose(file);
    return 0;
}