//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

struct metadata {
    char *filename;
    int filesize;
    char *mimetype;
};

struct metadata *extract_metadata(FILE *file) {
    struct metadata *metadata = malloc(sizeof(struct metadata));

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (strncmp(line, "filename=", 9) == 0) {
            char *filename_start = line + 9;
            while (filename_start[0]!= '\0' && filename_start[0]!= '&') {
                filename_start++;
            }
            metadata->filename = strndup(filename_start, strlen(filename_start) - 1);
        } else if (strncmp(line, "filesize=", 9) == 0) {
            char *filesize_start = line + 9;
            metadata->filesize = atoi(filesize_start);
        } else if (strncmp(line, "mimetype=", 9) == 0) {
            char *mimetype_start = line + 9;
            while (mimetype_start[0]!= '\0' && mimetype_start[0]!= '&') {
                mimetype_start++;
            }
            metadata->mimetype = strndup(mimetype_start, strlen(mimetype_start) - 1);
        }
    }

    return metadata;
}

void print_metadata(struct metadata *metadata) {
    printf("Filename: %s\n", metadata->filename);
    printf("File Size: %d bytes\n", metadata->filesize);
    printf("MIME Type: %s\n", metadata->mimetype);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s FILE\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    struct metadata *metadata = extract_metadata(file);
    print_metadata(metadata);

    free(metadata->filename);
    free(metadata->mimetype);
    free(metadata);

    fclose(file);
    return 0;
}