//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: introspective
// A humble attempt at a lossless compression algorithm in C, with a touch of reflection.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Defines a chunk of data.
typedef struct {
    char* data;
    size_t size;
} Chunk;

// Allocates a new chunk of data.
Chunk* new_chunk(size_t size) {
    Chunk* chunk = malloc(sizeof(Chunk));
    if (chunk == NULL) {
        fprintf(stderr, "Error allocating chunk\n");
        return NULL;
    }
    chunk->data = malloc(size);
    if (chunk->data == NULL) {
        fprintf(stderr, "Error allocating chunk data\n");
        free(chunk);
        return NULL;
    }
    chunk->size = size;
    return chunk;
}

// Frees a chunk of data.
void free_chunk(Chunk* chunk) {
    if (chunk == NULL) {
        return;
    }
    free(chunk->data);
    free(chunk);
}

// Compresses a chunk of data using a simple run-length encoding.
Chunk* compress(Chunk* chunk) {
    if (chunk == NULL) {
        return NULL;
    }

    // Create a new chunk for the compressed data.
    Chunk* compressed = new_chunk(chunk->size);
    if (compressed == NULL) {
        return NULL;
    }

    // Initialize the compressed data.
    size_t compressed_size = 0;
    size_t compressed_index = 0;

    // Iterate over the original data, counting consecutive occurrences of each character.
    char current_char = chunk->data[0];
    unsigned int current_count = 1;
    for (size_t i = 1; i < chunk->size; i++) {
        // If the current character is the same as the previous one, increment the count.
        if (chunk->data[i] == current_char) {
            current_count++;
        }
        // Otherwise, write the count and character to the compressed data.
        else {
            compressed->data[compressed_index++] = current_count;
            compressed->data[compressed_index++] = current_char;
            current_char = chunk->data[i];
            current_count = 1;
        }
    }

    // Write the final count and character to the compressed data.
    compressed->data[compressed_index++] = current_count;
    compressed->data[compressed_index++] = current_char;

    // Set the size of the compressed data.
    compressed->size = compressed_index;

    // Return the compressed data.
    return compressed;
}

// Decompresses a chunk of data using the simple run-length encoding.
Chunk* decompress(Chunk* chunk) {
    if (chunk == NULL) {
        return NULL;
    }

    // Create a new chunk for the decompressed data.
    Chunk* decompressed = new_chunk(chunk->size * 2);
    if (decompressed == NULL) {
        return NULL;
    }

    // Initialize the decompressed data.
    size_t decompressed_size = 0;
    size_t decompressed_index = 0;

    // Iterate over the compressed data, expanding each count and character.
    for (size_t i = 0; i < chunk->size; i += 2) {
        // Read the count and character from the compressed data.
        unsigned int count = chunk->data[i];
        char character = chunk->data[i + 1];

        // Expand the count and character into the decompressed data.
        for (unsigned int j = 0; j < count; j++) {
            decompressed->data[decompressed_index++] = character;
        }
    }

    // Set the size of the decompressed data.
    decompressed->size = decompressed_index;

    // Return the decompressed data.
    return decompressed;
}

// Prints the contents of a chunk of data.
void print_chunk(Chunk* chunk) {
    if (chunk == NULL) {
        return;
    }

    printf("Chunk:\n");
    printf("Size: %zu\n", chunk->size);
    printf("Data: ");
    for (size_t i = 0; i < chunk->size; i++) {
        printf("%c", chunk->data[i]);
    }
    printf("\n");
}

// Tests the compression and decompression functions.
void test() {
    // Create a test chunk of data.
    char* data = "Hello, world!";
    Chunk* chunk = new_chunk(strlen(data));
    if (chunk == NULL) {
        return;
    }
    memcpy(chunk->data, data, strlen(data));

    // Compress and decompress the test chunk of data.
    Chunk* compressed = compress(chunk);
    if (compressed == NULL) {
        free_chunk(chunk);
        return;
    }
    Chunk* decompressed = decompress(compressed);
    if (decompressed == NULL) {
        free_chunk(compressed);
        free_chunk(chunk);
        return;
    }

    // Print the original, compressed, and decompressed data.
    printf("Original:\n");
    print_chunk(chunk);
    printf("\nCompressed:\n");
    print_chunk(compressed);
    printf("\nDecompressed:\n");
    print_chunk(decompressed);

    // Free the chunks of data.
    free_chunk(chunk);
    free_chunk(compressed);
    free_chunk(decompressed);
}

int main() {
    // Run the test.
    test();

    return 0;
}