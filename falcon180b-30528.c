//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100
#define MAX_FILE_NAME_LENGTH 100

typedef struct {
    char *filename;
    FILE *file;
    int current_line;
    char line[MAX_LINE_LENGTH];
} EbookReader;

EbookReader *ebook_reader_create(const char *filename) {
    EbookReader *reader = malloc(sizeof(EbookReader));
    if (reader == NULL) {
        return NULL;
    }
    reader->filename = strdup(filename);
    if (reader->filename == NULL) {
        free(reader);
        return NULL;
    }
    reader->file = fopen(filename, "r");
    if (reader->file == NULL) {
        free(reader->filename);
        free(reader);
        return NULL;
    }
    reader->current_line = 0;
    reader->line[0] = '\0';
    return reader;
}

void ebook_reader_destroy(EbookReader *reader) {
    if (reader == NULL) {
        return;
    }
    if (reader->filename!= NULL) {
        free(reader->filename);
    }
    if (reader->file!= NULL) {
        fclose(reader->file);
    }
    free(reader);
}

int ebook_reader_next_line(EbookReader *reader) {
    if (reader == NULL) {
        return -1;
    }
    if (fgets(reader->line, MAX_LINE_LENGTH, reader->file) == NULL) {
        return -1;
    }
    reader->current_line++;
    return 0;
}

int ebook_reader_prev_line(EbookReader *reader) {
    if (reader == NULL) {
        return -1;
    }
    if (fseek(reader->file, -(MAX_LINE_LENGTH * 2), SEEK_CUR)!= 0) {
        return -1;
    }
    if (fgets(reader->line, MAX_LINE_LENGTH, reader->file) == NULL) {
        return -1;
    }
    reader->current_line--;
    return 0;
}

const char *ebook_reader_get_current_line(EbookReader *reader) {
    if (reader == NULL) {
        return NULL;
    }
    return reader->line;
}

int main() {
    EbookReader *reader = ebook_reader_create("example.txt");
    if (reader == NULL) {
        printf("Error: Could not create ebook reader.\n");
        return 1;
    }
    printf("Ebook reader created.\n");
    while (ebook_reader_next_line(reader) == 0) {
        printf("Line %d: %s", reader->current_line, ebook_reader_get_current_line(reader));
    }
    ebook_reader_destroy(reader);
    return 0;
}