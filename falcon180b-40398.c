//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FILE_NAME_LENGTH 256

typedef struct {
    char *filename;
    char *metadata;
} FileMetadata;

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        exit(1);
    }

    FileMetadata file_metadata;
    file_metadata.filename = argv[1];
    file_metadata.metadata = NULL;

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *metadata_start = strstr(line, "Metadata:");
        if (metadata_start!= NULL) {
            metadata_start += strlen("Metadata:");
            char *metadata_end = strchr(metadata_start, '\n');
            if (metadata_end!= NULL) {
                *metadata_end = '\0';
                file_metadata.metadata = strdup(metadata_start);
                break;
            }
        }
    }

    fclose(fp);

    if (file_metadata.metadata == NULL) {
        fprintf(stderr, "File does not contain metadata.\n");
        exit(1);
    }

    printf("Filename: %s\n", file_metadata.filename);
    printf("Metadata:\n%s\n", file_metadata.metadata);

    free(file_metadata.metadata);
    free(file_metadata.filename);
    return 0;
}