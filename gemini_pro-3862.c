//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct CSVReader {
    FILE *fp;
    char *line;
    size_t line_len;
    char *field;
    size_t field_len;
    int field_count;
};

struct CSVReader *CSVReader_new(FILE *fp) {
    struct CSVReader *reader = malloc(sizeof(struct CSVReader));
    if (reader == NULL) {
        return NULL;
    }
    reader->fp = fp;
    reader->line = NULL;
    reader->line_len = 0;
    reader->field = NULL;
    reader->field_len = 0;
    reader->field_count = 0;
    return reader;
}

void CSVReader_free(struct CSVReader *reader) {
    if (reader == NULL) {
        return;
    }
    if (reader->line != NULL) {
        free(reader->line);
    }
    if (reader->field != NULL) {
        free(reader->field);
    }
    free(reader);
}

int CSVReader_next(struct CSVReader *reader) {
    if (reader == NULL) {
        return -1;
    }
    if (reader->line == NULL) {
        reader->line = malloc(1024);
        if (reader->line == NULL) {
            return -1;
        }
        reader->line_len = 1024;
    }
    if (reader->field == NULL) {
        reader->field = malloc(1024);
        if (reader->field == NULL) {
            return -1;
        }
        reader->field_len = 1024;
    }
    reader->field_count = 0;
    while (1) {
        if (fgets(reader->line, reader->line_len, reader->fp) == NULL) {
            return -1;
        }
        if (reader->line[strlen(reader->line) - 1] == '\n') {
            reader->line[strlen(reader->line) - 1] = '\0';
        }
        if (reader->line[0] == '\0') {
            continue;
        }
        char *field = reader->line;
        while (*field != '\0') {
            if (*field == ',') {
                *field = '\0';
                field++;
                while (*field == ' ') {
                    field++;
                }
                reader->field[reader->field_count++] = field;
            }
            field++;
        }
        reader->field[reader->field_count++] = field;
        break;
    }
    return 0;
}

char *CSVReader_get(struct CSVReader *reader, int index) {
    if (reader == NULL || index < 0 || index >= reader->field_count) {
        return NULL;
    }
    return reader->field[index];
}

int main() {
    FILE *fp = fopen("input.csv", "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }
    struct CSVReader *reader = CSVReader_new(fp);
    if (reader == NULL) {
        perror("CSVReader_new");
        fclose(fp);
        return EXIT_FAILURE;
    }
    while (CSVReader_next(reader) == 0) {
        for (int i = 0; i < reader->field_count; i++) {
            printf("%s", CSVReader_get(reader, i));
            if (i < reader->field_count - 1) {
                printf(",");
            }
        }
        printf("\n");
    }
    CSVReader_free(reader);
    fclose(fp);
    return EXIT_SUCCESS;
}