//Falcon-180B DATASET v1.0 Category: File handling ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1000
#define MAX_FILE_NAME_LENGTH 50

typedef struct {
    char filename[MAX_FILE_NAME_LENGTH];
    FILE* fp;
} FILE_HANDLE;

void open_file(FILE_HANDLE* fh, const char* filename) {
    strcpy(fh->filename, filename);
    fh->fp = fopen(filename, "r");
    if (fh->fp == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }
}

void close_file(FILE_HANDLE* fh) {
    if (fh->fp!= NULL) {
        fclose(fh->fp);
        fh->fp = NULL;
    }
}

char* read_line(FILE_HANDLE* fh) {
    char* line = (char*) malloc(MAX_LINE_LENGTH);
    if (fgets(line, MAX_LINE_LENGTH, fh->fp) == NULL) {
        return NULL;
    }
    line[strcspn(line, "\n")] = '\0'; // remove newline character
    return line;
}

void write_line(FILE_HANDLE* fh, const char* line) {
    fprintf(fh->fp, "%s", line);
    fprintf(fh->fp, "\n");
}

int main() {
    FILE_HANDLE input_file;
    FILE_HANDLE output_file;

    open_file(&input_file, "input.txt");
    open_file(&output_file, "output.txt");

    char* line = read_line(&input_file);
    while (line!= NULL) {
        if (strlen(line) > 10) {
            write_line(&output_file, line);
        }
        line = read_line(&input_file);
    }

    close_file(&input_file);
    close_file(&output_file);

    return 0;
}