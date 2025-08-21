//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10 MB

struct metadata {
    char *filename;
    int filesize;
    char *filetype;
    char *created_at;
    char *modified_at;
};

struct metadata *extract_metadata(char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        return NULL;
    }

    struct metadata *metadata = malloc(sizeof(struct metadata));
    if (!metadata) {
        fclose(file);
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    metadata->filesize = ftell(file);

    char *extension = strrchr(filename, '.');
    if (extension) {
        metadata->filetype = strdup(extension + 1);
    } else {
        metadata->filetype = strdup("unknown");
    }

    metadata->filename = strdup(filename);

    time_t created_time = 0, modified_time = 0;
    if (fstat(fileno(file), &created_time) == 0 &&
        fstat(fileno(file), &modified_time) == 0) {
        metadata->created_at = ctime(&created_time);
        metadata->modified_at = ctime(&modified_time);
    } else {
        metadata->created_at = strdup("unknown");
        metadata->modified_at = strdup("unknown");
    }

    fclose(file);
    return metadata;
}

void print_metadata(struct metadata *metadata) {
    printf("filename: %s\n", metadata->filename);
    printf("filesize: %d bytes\n", metadata->filesize);
    printf("filetype: %s\n", metadata->filetype);
    printf("created at: %s\n", metadata->created_at);
    printf("modified at: %s\n", metadata->modified_at);
}

void free_metadata(struct metadata *metadata) {
    free(metadata->filename);
    free(metadata->filetype);
    free(metadata->created_at);
    free(metadata->modified_at);
    free(metadata);
}

int main() {
    char *filename = "example.txt";
    struct metadata *metadata = extract_metadata(filename);

    if (metadata) {
        print_metadata(metadata);
        free_metadata(metadata);
    } else {
        printf("error extracting metadata\n");
    }

    return 0;
}