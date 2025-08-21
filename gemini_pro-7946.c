//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char *data;
    size_t size;
} DataBuffer;

typedef struct {
    unsigned char *compressedData;
    size_t compressedSize;
} CompressedData;

typedef struct {
    DataBuffer *data;
    CompressedData *compressedData;
} CompressionResult;

CompressionResult *compress(DataBuffer *data) {
    // Allocate memory for the compressed data.
    CompressedData *compressedData = malloc(sizeof(CompressedData));
    if (compressedData == NULL) {
        return NULL;
    }

    // Compress the data.
    compressedData->compressedSize = 0;
    for (size_t i = 0; i < data->size; i++) {
        // Check if the current byte is the same as the previous byte.
        if (i != 0 && data->data[i] == data->data[i - 1]) {
            // If so, increment the count of consecutive identical bytes.
            compressedData->compressedSize++;
        } else {
            // If not, write the current byte to the compressed data.
            compressedData->compressedSize++;
            compressedData->compressedData[compressedData->compressedSize - 1] = data->data[i];
        }
    }

    // Return the compression result.
    CompressionResult *compressionResult = malloc(sizeof(CompressionResult));
    if (compressionResult == NULL) {
        free(compressedData);
        return NULL;
    }
    compressionResult->data = data;
    compressionResult->compressedData = compressedData;
    return compressionResult;
}

DataBuffer *decompress(CompressedData *compressedData) {
    // Allocate memory for the decompressed data.
    DataBuffer *data = malloc(sizeof(DataBuffer));
    if (data == NULL) {
        return NULL;
    }

    // Decompress the data.
    data->size = 0;
    for (size_t i = 0; i < compressedData->compressedSize; i++) {
        // Check if the current byte represents a count of consecutive identical bytes.
        if (compressedData->compressedData[i] > 0) {
            // If so, write the previous byte to the decompressed data the specified number of times.
            for (size_t j = 0; j < compressedData->compressedData[i]; j++) {
                data->data[data->size++] = compressedData->compressedData[i - 1];
            }
        } else {
            // If not, write the current byte to the decompressed data.
            data->data[data->size++] = compressedData->compressedData[i];
        }
    }

    // Return the decompressed data.
    return data;
}

// Test the compression and decompression functions.
int main() {
    // Create a string to compress.
    char *input = "This is a sample string to compress.";
    DataBuffer data;
    data.data = (unsigned char *)input;
    data.size = strlen(input) + 1;

    // Compress the string.
    CompressionResult *compressionResult = compress(&data);
    if (compressionResult == NULL) {
        printf("Error: could not compress data.\n");
        return 1;
    }

    // Decompress the compressed string.
    DataBuffer *decompressedData = decompress(compressionResult->compressedData);
    if (decompressedData == NULL) {
        printf("Error: could not decompress data.\n");
        return 1;
    }

    // Print the original, compressed, and decompressed strings.
    printf("Original string: %s\n", input);
    printf("Compressed size: %lu\n", compressionResult->compressedData->compressedSize);
    printf("Decompressed string: %s\n", decompressedData->data);

    // Free the allocated memory.
    free(decompressedData->data);
    free(decompressedData);
    free(compressionResult->compressedData);
    free(compressionResult->data);

    return 0;
}