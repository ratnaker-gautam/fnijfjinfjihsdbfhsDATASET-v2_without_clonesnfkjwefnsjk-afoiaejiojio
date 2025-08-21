//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10 MB

typedef struct {
    char *name;
    unsigned int size;
    unsigned char *data;
} File;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    FILE *fp = fopen(filename, "rb");

    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        return 1;
    }

    fseek(fp, 0, SEEK_END);
    unsigned int filesize = ftell(fp);

    if (filesize > MAX_FILE_SIZE) {
        printf("Error: file is too large (%d bytes)\n", filesize);
        fclose(fp);
        return 1;
    }

    rewind(fp);

    File file = {
       .name = filename,
       .size = filesize,
       .data = malloc(filesize)
    };

    if (file.data == NULL) {
        printf("Error: could not allocate memory for file data\n");
        fclose(fp);
        return 1;
    }

    if (fread(file.data, 1, filesize, fp)!= filesize) {
        printf("Error: could not read file data\n");
        free(file.data);
        fclose(fp);
        return 1;
    }

    fclose(fp);

    unsigned int i;
    for (i = 0; i < filesize; i++) {
        if (!isprint(file.data[i])) {
            printf("Warning: non-printable character found at offset %d\n", i);
        }
    }

    free(file.data);
    return 0;
}