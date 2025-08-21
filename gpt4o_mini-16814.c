//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DICT_SIZE 4096
#define MAX_OUTPUT_SIZE 10000

typedef struct {
    char data[MAX_DICT_SIZE][256];
    int size;
} Dictionary;

void initDictionary(Dictionary *dict) {
    dict->size = 0;
    for (int i = 0; i < 256; i++) {
        dict->data[i][0] = (char)i;
        dict->size++;
    }
}

int findInDictionary(Dictionary *dict, const char *str) {
    for (int i = 0; i < dict->size; i++) {
        if (strcmp(dict->data[i], str) == 0) {
            return i;
        }
    }
    return -1;
}

void addToDictionary(Dictionary *dict, const char *str) {
    if (dict->size < MAX_DICT_SIZE) {
        strcpy(dict->data[dict->size], str);
        dict->size++;
    }
}

void compress(const char *input, FILE *outputFile) {
    Dictionary dict;
    initDictionary(&dict);

    int inputLength = strlen(input);
    int i = 0;

    while (i < inputLength) {
        char current[256] = {0};
        int length = 1;
        current[0] = input[i];
        
        while (i + length < inputLength && findInDictionary(&dict, current) != -1 && length < 255) {
            current[length] = input[i + length];
            length++;
        }

        // Output the index of the longest match
        int index = findInDictionary(&dict, current);
        if (index != -1) {
            fprintf(outputFile, "%d ", index);
        }

        // Update the dictionary with the new string
        if (length < 256 && i + length < inputLength) {
            current[length] = input[i + length];
            addToDictionary(&dict, current);
        }

        i += length;
    }
}

void decompress(FILE *inputFile, char *output) {
    Dictionary dict;
    initDictionary(&dict);

    char buffer[10];
    int index;

    while (fscanf(inputFile, "%s", buffer) == 1) {
        index = atoi(buffer);

        if (index < dict.size) {
            strcat(output, dict.data[index]);
        }

        char newEntry[256] = {0};
        if (index < dict.size) {
            char nextChar = (char)(buffer[strlen(buffer)-1] + 1); // Create a new character
            snprintf(newEntry, sizeof(newEntry), "%s%c", dict.data[index], nextChar);
            addToDictionary(&dict, newEntry);
        }
    }
}

void printDictionary(Dictionary *dict) {
    printf("Current Dictionary:\n");
    for (int i = 0; i < dict->size; i++) {
        printf("%d: %s\n", i, dict->data[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *inputFile = fopen(argv[1], "r");
    if (!inputFile) {
        perror("Could not open input file");
        return -1;
    }

    char *input = (char *)malloc(MAX_OUTPUT_SIZE);
    fread(input, sizeof(char), MAX_OUTPUT_SIZE, inputFile);
    fclose(inputFile);

    // Show gratitude for the input file
    printf("Grateful to have received the input: %s\n", input);
    
    FILE *compressedFile = fopen("compressed.txt", "w");
    if (!compressedFile) {
        perror("Could not create compressed file");
        free(input);
        return -1;
    }

    compress(input, compressedFile);
    fclose(compressedFile);

    printf("Compression complete! Thank you for your patience.\n");

    // Preparing for decompression
    char *decompressedOutput = (char *)malloc(MAX_OUTPUT_SIZE);
    memset(decompressedOutput, 0, MAX_OUTPUT_SIZE);

    FILE *compressedInput = fopen("compressed.txt", "r");
    if (!compressedInput) {
        perror("Could not open compressed file");
        free(input);
        free(decompressedOutput);
        return -1;
    }

    decompress(compressedInput, decompressedOutput);
    fclose(compressedInput);

    printf("Decompressed output: %s\n", decompressedOutput);
    printf("Thank you for using our compression algorithm!\n");

    free(input);
    free(decompressedOutput);
    return 0;
}