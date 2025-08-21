//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_COLUMNS 16

typedef struct {
    char **data;
    int num_rows;
    int num_columns;
} csv_reader_t;

csv_reader_t *csv_reader_new(const char *filename) {
    csv_reader_t *reader = malloc(sizeof(csv_reader_t));
    if (!reader) {
        return NULL;
    }

    FILE *fp = fopen(filename, "r");
    if (!fp) {
        free(reader);
        return NULL;
    }

    char line[MAX_LINE_LENGTH];
    int num_rows = 0;
    int num_columns = 0;
    while (fgets(line, MAX_LINE_LENGTH, fp)) {
        num_rows++;
        char *ptr = line;
        while (*ptr) {
            if (*ptr == ',') {
                num_columns++;
            }
            ptr++;
        }
    }

    reader->data = malloc(sizeof(char *) * num_rows);
    if (!reader->data) {
        free(reader);
        fclose(fp);
        return NULL;
    }

    rewind(fp);

    int i = 0;
    while (fgets(line, MAX_LINE_LENGTH, fp)) {
        reader->data[i] = malloc(sizeof(char) * strlen(line) + 1);
        if (!reader->data[i]) {
            for (int j = 0; j < i; j++) {
                free(reader->data[j]);
            }
            free(reader->data);
            free(reader);
            fclose(fp);
            return NULL;
        }
        strcpy(reader->data[i], line);
        i++;
    }

    reader->num_rows = num_rows;
    reader->num_columns = num_columns;

    fclose(fp);

    return reader;
}

void csv_reader_free(csv_reader_t *reader) {
    for (int i = 0; i < reader->num_rows; i++) {
        free(reader->data[i]);
    }
    free(reader->data);
    free(reader);
}

int main() {
    csv_reader_t *reader = csv_reader_new("data.csv");
    if (!reader) {
        printf("Error opening file\n");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < reader->num_rows; i++) {
        for (int j = 0; j < reader->num_columns; j++) {
            printf("%s ", reader->data[i][j]);
        }
        printf("\n");
    }

    csv_reader_free(reader);

    return EXIT_SUCCESS;
}