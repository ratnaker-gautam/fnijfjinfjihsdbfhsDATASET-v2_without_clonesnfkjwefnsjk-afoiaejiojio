//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma once

typedef struct Metadata {
    char name[256];
    int value;
} Metadata;

typedef struct MetadataExtractor {
    char signature[16];
    int size;
    Metadata* metadata;
} MetadataExtractor;

MetadataExtractor extractMetadata(char* buffer, int length) {
    MetadataExtractor metadataExtractor;

    if (strncmp(buffer, "METADATA", 7) != 0) {
        printf("Invalid buffer signature\n");
        exit(1);
    }

    metadataExtractor.size = *(int*)(buffer + 8);
    metadataExtractor.metadata = malloc(metadataExtractor.size);

    for (int i = 0; i < metadataExtractor.size / sizeof(Metadata); i++) {
        Metadata* metadata = metadataExtractor.metadata + i;
        memcpy(metadata->name, buffer + 12 + i * 28, 255);
        metadata->name[255] = '\0';
        metadata->value = *(int*)(buffer + 12 + i * 28 + 256);
    }

    return metadataExtractor;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <buffer>\n", argv[0]);
        exit(1);
    }

    char* buffer = argv[1];
    MetadataExtractor metadataExtractor = extractMetadata(buffer, strlen(buffer));

    printf("Extracted metadata:\n");
    for (int i = 0; i < metadataExtractor.size / sizeof(Metadata); i++) {
        Metadata* metadata = metadataExtractor.metadata + i;
        printf("Name: %s, Value: %d\n", metadata->name, metadata->value);
    }

    free(metadataExtractor.metadata);
    return 0;
}