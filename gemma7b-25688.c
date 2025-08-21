//Gemma-7B DATASET v1.0 Category: File handling ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

struct FileHandler {
    FILE *fp;
    char filename[256];
    int lines_read;
    int lines_written;
};

void FileHandler_init(struct FileHandler *fh) {
    fh->fp = NULL;
    fh->filename[0] = '\0';
    fh->lines_read = 0;
    fh->lines_written = 0;
}

void FileHandler_open(struct FileHandler *fh, char *filename) {
    fclose(fh->fp);
    fh->fp = fopen(filename, "r");
    if (fh->fp == NULL) {
        perror("Error opening file");
        exit(1);
    }
    fh->filename[0] = '\0';
    strcpy(fh->filename, filename);
}

void FileHandler_close(struct FileHandler *fh) {
    fclose(fh->fp);
    fh->fp = NULL;
}

void FileHandler_read_lines(struct FileHandler *fh, int num_lines) {
    char line[256];
    int i = 0;
    for (i = 0; i < num_lines && fgets(line, 256, fh->fp) != NULL; i++) {
        fh->lines_read++;
    }
}

void FileHandler_write_lines(struct FileHandler *fh, char *lines, int num_lines) {
    int i = 0;
    for (i = 0; i < num_lines && fputs(lines[i], fh->fp) != EOF; i++) {
        fh->lines_written++;
    }
}

int main() {
    struct FileHandler file_handler;
    FileHandler_init(&file_handler);
    FileHandler_open(&file_handler, "my_file.txt");
    FileHandler_read_lines(&file_handler, 10);
    FileHandler_write_lines(&file_handler, "New lines", 5);
    FileHandler_close(&file_handler);

    return 0;
}