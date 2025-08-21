//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FIELDS 100
#define BUF_SIZE 256

typedef struct {
    char *field[MAX_FIELDS];
    size_t size;
} CsvRow;

int csv_parse_line(char *line, CsvRow *row) {
    size_t capacity = MAX_FIELDS, i = 0;
    char **field = malloc(capacity * sizeof(char*));
    char *token = strtok(line, ",");

    while (token != NULL) {
        if (row->size >= capacity) {
            capacity *= 2;
            field = realloc(field, capacity * sizeof(char*));
        }
        row->field[row->size] = token;
        row->size++;

        token = strtok(NULL, ",");
    }

    free(field);
    return row->size;
}

int main(int argc, char *argv[]) {
    FILE *fp;
    CsvRow row;
    char buffer[BUF_SIZE];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv-file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (!fp) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(buffer, BUF_SIZE, fp)) {
        row.size = 0;
        if (csv_parse_line(buffer, &row)) {
            for (size_t i = 0; i < row.size; ++i) {
                printf("%s%s", row.field[i], i == row.size - 1 ? "" : ",");
            }
            printf("\n");
        } else {
            fprintf(stderr, "Error parsing line: %s\n", buffer);
        }
    }

    fclose(fp);
    return 0;
}