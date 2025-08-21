//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10 MB

typedef struct {
    char *filename;
    char *content;
    size_t size;
} FileData;

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error: Could not open file '%s'.\n", filename);
        return 1;
    }

    fseek(file, 0, SEEK_END);
    size_t file_size = ftell(file);
    if (file_size > MAX_FILE_SIZE) {
        fprintf(stderr, "Error: File '%s' is too large (%zu bytes).\n", filename, file_size);
        fclose(file);
        return 1;
    }

    rewind(file);
    FileData data = {
       .filename = filename,
       .content = malloc(file_size + 1),
       .size = file_size
    };

    if (!data.content) {
        fprintf(stderr, "Error: Out of memory.\n");
        fclose(file);
        return 1;
    }

    if (fread(data.content, 1, data.size, file)!= data.size) {
        fprintf(stderr, "Error: Could not read file '%s'.\n", filename);
        free(data.content);
        fclose(file);
        return 1;
    }

    data.content[data.size] = '\0';
    fclose(file);

    printf("File metadata for '%s':\n", filename);
    printf("  Size: %zu bytes\n", data.size);
    printf("  Content:\n");
    printf("%s", data.content);

    free(data.content);
    return 0;
}