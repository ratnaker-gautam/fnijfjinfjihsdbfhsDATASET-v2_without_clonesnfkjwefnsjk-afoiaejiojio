//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10 MB

typedef struct {
    char *filename;
    FILE *file;
    unsigned char buffer[MAX_FILE_SIZE];
    size_t buffersize;
    size_t filesize;
} FileData;

void readfile(FileData *file) {
    file->buffersize = 0;
    file->filesize = 0;
    rewind(file->file);
    while (fread(file->buffer, 1, MAX_FILE_SIZE, file->file) > 0) {
        file->buffersize += MAX_FILE_SIZE;
        file->filesize += MAX_FILE_SIZE;
    }
}

int isvirus(unsigned char *buffer, size_t filesize) {
    if (filesize < 4) {
        return 0;
    }
    if (buffer[0] == 0x55 && buffer[1] == 0xAA) {
        // MZ header
        return 1;
    }
    return 0;
}

void printfileinfo(FileData *file) {
    printf("Filename: %s\n", file->filename);
    printf("File size: %zu bytes\n", file->filesize);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FileData file;
    file.filename = argv[1];
    file.file = fopen(file.filename, "rb");
    if (file.file == NULL) {
        printf("Error: could not open file '%s'\n", file.filename);
        return 1;
    }
    readfile(&file);
    if (isvirus(file.buffer, file.filesize)) {
        printf("Warning: file '%s' may contain a virus!\n", file.filename);
    } else {
        printf("File '%s' is clean.\n", file.filename);
    }
    printfileinfo(&file);
    fclose(file.file);
    return 0;
}