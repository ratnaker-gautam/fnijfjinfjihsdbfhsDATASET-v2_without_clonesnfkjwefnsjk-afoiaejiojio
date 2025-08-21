//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: introspective
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define METADATA_TYPE_CHAR_FLAG

#ifdef METADATA_TYPE_CHAR_FLAG
typedef char Metadata;
#else
typedef uint8_t Metadata;
#endif

struct MetadataExtractor {
    Metadata metadata;
    int metadata_offset;
    int metadata_size;
};

struct MetadataExtractor *MetadataExtractor_create(void) {
    struct MetadataExtractor *extractor = malloc(sizeof(*extractor));
    if (extractor == NULL) {
        return NULL;
    }

    extractor->metadata = 0;
    extractor->metadata_offset = -1;
    extractor->metadata_size = -1;

    return extractor;
}

void MetadataExtractor_destroy(struct MetadataExtractor *extractor) {
    free(extractor);
}

int MetadataExtractor_extract(struct MetadataExtractor *extractor, void *data, int data_size) {
    int offset = extractor->metadata_offset;
    int size = extractor->metadata_size;

    if (offset < 0 || offset >= data_size) {
        return -1;
    }

    if (size < 0 || size > data_size - offset) {
        return -1;
    }

    extractor->metadata = *((Metadata *) (data + offset));
    return size;
}

int main(void) {
    struct MetadataExtractor *extractor = MetadataExtractor_create();
    if (extractor == NULL) {
        return EXIT_FAILURE;
    }

    // Set the metadata offset and size.
    extractor->metadata_offset = 0;
    extractor->metadata_size = 1;

    // Create a buffer of data to extract the metadata from.
    char data[] = "Hello, world!";

    // Extract the metadata.
    int result = MetadataExtractor_extract(extractor, data, sizeof(data));
    if (result < 0) {
        fprintf(stderr, "Error extracting metadata: %d\n", result);
        MetadataExtractor_destroy(extractor);
        return EXIT_FAILURE;
    }

    // Print the extracted metadata.
    printf("Metadata: %c\n", extractor->metadata);

    MetadataExtractor_destroy(extractor);

    return EXIT_SUCCESS;
}