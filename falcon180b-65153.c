//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000000
#define MAX_LINE_SIZE 1000

typedef struct {
    char *filename;
    FILE *file;
    int line_number;
    int total_lines;
    char *line;
} EbookReader;

void init_ebook_reader(EbookReader *reader, const char *filename) {
    reader->filename = strdup(filename);
    reader->file = fopen(filename, "r");
    reader->line_number = 0;
    reader->total_lines = 0;
    reader->line = malloc(MAX_LINE_SIZE * sizeof(char));
}

void close_ebook_reader(EbookReader *reader) {
    if (reader->file!= NULL) {
        fclose(reader->file);
    }
    free(reader->filename);
    free(reader->line);
}

void read_line(EbookReader *reader) {
    char *buffer = malloc(MAX_LINE_SIZE * sizeof(char));
    if (fgets(buffer, MAX_LINE_SIZE, reader->file) == NULL) {
        reader->line = NULL;
        reader->total_lines = 0;
        return;
    }
    reader->line = strdup(buffer);
    reader->total_lines++;
    reader->line_number++;
}

void print_line(EbookReader *reader) {
    printf("Line %d: %s\n", reader->line_number, reader->line);
}

int main() {
    EbookReader reader;
    init_ebook_reader(&reader, "example.txt");

    while (reader.line!= NULL) {
        print_line(&reader);
        read_line(&reader);
    }

    close_ebook_reader(&reader);
    return 0;
}