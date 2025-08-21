//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BIT_LENGTH 12
#define MAX_DICT_SIZE (1 << MAX_BIT_LENGTH)

typedef struct {
    unsigned char *data;
    size_t size;
} CompressedData;

typedef struct {
    unsigned short code;
    char length;
} DictionaryEntry;

DictionaryEntry dictionary[MAX_DICT_SIZE];
int dictSize = 256; // Initialize with 256 symbols

void initializeDictionary() {
    for (int i = 0; i < 256; i++) {
        dictionary[i].code = i;
        dictionary[i].length = 8; // E.g., 8 bits for the first 256 chars
    }
}

CompressedData compressLZW(const unsigned char *input, size_t inputSize) {
    CompressedData compressed = {NULL, 0};
    size_t maxOutputSize = inputSize * sizeof(unsigned short); // Worst case
    compressed.data = (unsigned char *)malloc(maxOutputSize);
    
    if (!compressed.data) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    unsigned short nextCode = 256; // Next available code
    unsigned short code = input[0];
    size_t outputIndex = 0;

    for (size_t i = 1; i < inputSize; i++) {
        unsigned char nextChar = input[i];
        unsigned short combinedCode = (code << 8) | nextChar;

        // Check if the combined code exists in the dictionary
        int found = 0;
        for (int j = 0; j < dictSize; j++) {
            if (dictionary[j].code == combinedCode) {
                code = combinedCode;
                found = 1;
                break;
            }
        }

        if (!found) {
            // Emit the code for the current sequence
            compressed.data[outputIndex++] = code & 0xFF;
            compressed.data[outputIndex++] = (code >> 8) & 0xFF;

            // Add the new combination to the dictionary if there's space
            if (nextCode < MAX_DICT_SIZE) {
                dictionary[nextCode].code = combinedCode;
                dictionary[nextCode].length = 12; // Storing 12-bit codes
                nextCode++;
            }

            code = nextChar; // Start a new sequence
        }
    }

    // Emit the final code
    compressed.data[outputIndex++] = code & 0xFF;
    compressed.data[outputIndex++] = (code >> 8) & 0xFF;

    compressed.size = outputIndex;
    return compressed;
}

void writeCompressedData(const char *filename, CompressedData compressed) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Could not open output file: %s\n", filename);
        free(compressed.data);
        exit(EXIT_FAILURE);
    }
    
    fwrite(compressed.data, sizeof(unsigned char), compressed.size, file);
    fclose(file);
    free(compressed.data);
}

void cleanup() {
    // Nothing to clean up in this simple example
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input file> <output file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *inputFile = argv[1];
    const char *outputFile = argv[2];

    // Read input file
    FILE *file = fopen(inputFile, "rb");
    if (!file) {
        fprintf(stderr, "Could not open input file: %s\n", inputFile);
        return EXIT_FAILURE;
    }

    fseek(file, 0, SEEK_END);
    size_t inputSize = ftell(file);
    fseek(file, 0, SEEK_SET);

    unsigned char *inputData = (unsigned char *)malloc(inputSize);
    if (!inputData) {
        fprintf(stderr, "Memory allocation for input failed!\n");
        fclose(file);
        return EXIT_FAILURE;
    }

    fread(inputData, sizeof(unsigned char), inputSize, file);
    fclose(file);

    // Initialize the dictionary
    initializeDictionary();

    // Compress the data
    CompressedData compressed = compressLZW(inputData, inputSize);

    // Write the compressed data to the output file
    writeCompressedData(outputFile, compressed);
    
    // Clean up
    free(inputData);
    cleanup();

    printf("Compression complete! Output written to %s\n", outputFile);
    return EXIT_SUCCESS;
}