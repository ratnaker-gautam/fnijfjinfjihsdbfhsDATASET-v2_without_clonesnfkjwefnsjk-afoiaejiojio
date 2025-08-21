//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#pragma pack(push, 1)
typedef struct {
    char magic[4];
    int version;
    char name[32];
    int size;
} MetadataHeader;

typedef struct {
    MetadataHeader header;
    char data[1];
} Metadata;
#pragma pack(pop)

bool is_valid_metadata(const void* metadata, size_t size) {
    if (size < sizeof(Metadata)) return false;
    Metadata* meta = (Metadata*) metadata;
    if (memcmp(meta->header.magic, "META", 4) != 0) return false;
    if (ntohl(meta->header.version) != 0x0101) return false;
    return true;
}

size_t extract_metadata(const void* buffer, size_t size, void* out_metadata) {
    if (!is_valid_metadata(buffer, size)) return 0;
    Metadata* meta = (Metadata*) buffer;
    memcpy(out_metadata, meta, sizeof(Metadata));
    return sizeof(Metadata);
}

void print_metadata(const void* metadata, size_t size) {
    if (!is_valid_metadata(metadata, size)) {
        fprintf(stderr, "Invalid metadata\n");
        return;
    }
    Metadata* meta = (Metadata*) metadata;
    printf("Magic: %.*s\n", (int) sizeof(meta->header.magic), meta->header.magic);
    printf("Version: %d.%d\n", (meta->header.version >> 8) & 0xFF, meta->header.version & 0xFF);
    printf("Name: %.*s\n", (int) sizeof(meta->header.name), meta->header.name);
    printf("Size: %d bytes\n", ntohl(meta->header.size));
}

int main(int argc, char** argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "rb");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    size_t file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    void* buffer = malloc(file_size);
    if (!buffer) {
        perror("Error allocating memory");
        fclose(file);
        return 1;
    }

    size_t read_bytes = fread(buffer, 1, file_size, file);
    if (read_bytes != file_size) {
        fprintf(stderr, "Error reading file\n");
        free(buffer);
        fclose(file);
        return 1;
    }

    fclose(file);

    void* metadata = NULL;
    size_t metadata_size = extract_metadata(buffer, file_size, &metadata);
    if (metadata_size == 0) {
        free(buffer);
        fprintf(stderr, "No valid metadata found\n");
        return 1;
    }

    print_metadata(metadata, metadata_size);

    free(metadata);
    free(buffer);

    return 0;
}