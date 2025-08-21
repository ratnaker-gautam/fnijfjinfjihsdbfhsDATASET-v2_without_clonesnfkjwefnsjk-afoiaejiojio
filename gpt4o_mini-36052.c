//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char character;
    int count;
} RLENode;

void compressRLE(const char *input, RLENode **compressed, int *size) {
    if (input == NULL || strlen(input) == 0) {
        *compressed = NULL;
        *size = 0;
        return;
    }

    int length = strlen(input);
    *compressed = (RLENode *) calloc(length, sizeof(RLENode));
    if (*compressed == NULL) {
        perror("Failed to allocate memory for compression");
        exit(EXIT_FAILURE);
    }

    int index = 0;
    for (int i = 0; i < length; ) {
        char current = input[i];
        int count = 0;

        while (i < length && input[i] == current) {
            count++;
            i++;
        }
        
        (*compressed)[index].character = current;
        (*compressed)[index].count = count;
        index++;
    }
    
    *size = index;
}

void printCompressedRLE(const RLENode *compressed, int size) {
    if (compressed == NULL || size <= 0) {
        printf("No data to display.\n");
        return;
    }

    printf("Compressed Data:\n");
    for (int i = 0; i < size; i++) {
        printf("%c%d ", compressed[i].character, compressed[i].count);
    }
    printf("\n");
}

void freeCompressedData(RLENode *compressed) {
    free(compressed);
}

int main() {
    char inputString[256];

    printf("Enter a string to compress: ");
    if (fgets(inputString, sizeof(inputString), stdin) == NULL) {
        perror("Error reading input");
        return EXIT_FAILURE;
    }

    // Remove newline character if present
    size_t len = strlen(inputString);
    if (len > 0 && inputString[len - 1] == '\n') {
        inputString[len - 1] = '\0';
    }

    RLENode *compressedData;
    int compressedSize;

    compressRLE(inputString, &compressedData, &compressedSize);
    printCompressedRLE(compressedData, compressedSize);
    freeCompressedData(compressedData);

    return EXIT_SUCCESS;
}