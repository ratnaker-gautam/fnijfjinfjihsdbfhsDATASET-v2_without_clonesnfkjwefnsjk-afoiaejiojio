//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char magic[2];
    int version;
    int num_files;
    int file_size;
} header_t;

typedef struct {
    int size;
    char name[32];
} file_t;

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    header_t header;
    fread(&header, sizeof(header), 1, fp);

    if (strncmp(header.magic, "CDFS", 4)!= 0) {
        printf("Invalid file format.\n");
        fclose(fp);
        return 1;
    }

    printf("Version: %d\n", header.version);
    printf("Number of files: %d\n", header.num_files);
    printf("File size: %d bytes\n", header.file_size);

    file_t *files = malloc(header.num_files * sizeof(file_t));
    if (files == NULL) {
        printf("Error allocating memory.\n");
        fclose(fp);
        return 1;
    }

    for (int i = 0; i < header.num_files; i++) {
        fread(&files[i], sizeof(file_t), 1, fp);
        printf("File %d: %s\n", i + 1, files[i].name);
    }

    free(files);
    fclose(fp);

    return 0;
}