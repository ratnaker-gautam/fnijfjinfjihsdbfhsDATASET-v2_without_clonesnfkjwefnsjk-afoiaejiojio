//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA_LENGTH 256

typedef struct {
    char key[16];
    char value[MAX_METADATA_LENGTH];
} Metadata;

void extract_metadata(const char* filename, Metadata* metadata) {
    FILE* file = fopen(filename, "rb");

    if (!file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    char magic_number[4];
    fread(magic_number, sizeof(magic_number), 1, file);

    if (strncmp(magic_number, "CMET", 4) != 0) {
        fprintf(stderr, "File %s is not a C metadata file\n", filename);
        fclose(file);
        return;
    }

    fread(metadata, sizeof(Metadata), 1, file);

    fclose(file);
}

int main(int argc, char** argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    Metadata metadata;

    extract_metadata(argv[1], &metadata);

    printf("File %s metadata:\n", argv[1]);
    printf("------------------\n");

    printf("%s: %s\n", metadata.key, metadata.value);

    return 0;
}

// The C metadata file format, a poem in bytes
// 4 bytes: CMET
// 1 Metadata structure:
//   16 bytes: key
//   256 bytes: value
//   total: 260 bytes