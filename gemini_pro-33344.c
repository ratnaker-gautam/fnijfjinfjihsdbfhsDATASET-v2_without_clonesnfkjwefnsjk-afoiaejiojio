//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *line;
    size_t size;
} CSVLine;

typedef struct {
    FILE *file;
    CSVLine line;
    char delimiter;
} CSVReader;

CSVReader *csv_reader_open(const char *filename, char delimiter) {
    CSVReader *reader = malloc(sizeof(CSVReader));
    if (reader == NULL) {
        return NULL;
    }
    reader->file = fopen(filename, "r");
    if (reader->file == NULL) {
        free(reader);
        return NULL;
    }
    reader->line.size = 0;
    reader->line.line = NULL;
    reader->delimiter = delimiter;
    return reader;
}

void csv_reader_close(CSVReader *reader) {
    if (reader->file != NULL) {
        fclose(reader->file);
    }
    if (reader->line.line != NULL) {
        free(reader->line.line);
    }
    free(reader);
}

int csv_reader_next_line(CSVReader *reader) {
    size_t size = reader->line.size;
    char *line = reader->line.line;
    int c;
    while ((c = getc(reader->file)) != EOF) {
        if (c == reader->delimiter) {
            break;
        }
        if (size == 0) {
            size = 16;
            line = malloc(size);
            if (line == NULL) {
                return -1;
            }
        } else if (size == reader->line.size) {
            size *= 2;
            line = realloc(line, size);
            if (line == NULL) {
                return -1;
            }
        }
        line[reader->line.size++] = c;
    }
    if (reader->line.size == 0) {
        return EOF;
    }
    line[reader->line.size] = '\0';
    reader->line.line = line;
    return 0;
}

char *csv_reader_get_line(CSVReader *reader) {
    return reader->line.line;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }
    CSVReader *reader = csv_reader_open(argv[1], ',');
    if (reader == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        return EXIT_FAILURE;
    }
    while (csv_reader_next_line(reader) != EOF) {
        printf("%s\n", csv_reader_get_line(reader));
    }
    csv_reader_close(reader);
    return EXIT_SUCCESS;
}