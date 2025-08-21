//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

typedef struct {
    char *data;
    size_t size;
} CompressedData;

CompressedData compress(const char *input) {
    CompressedData result;
    size_t input_len = strlen(input);
    result.data = (char *)malloc(input_len + 1);
    
    if (!result.data) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    char current_char = input[0];
    int count = 1;
    size_t index = 0;

    for (size_t i = 1; i < input_len; i++) {
        if (input[i] == current_char) {
            count++;
        } else {
            index += sprintf(result.data + index, "%c%d", current_char, count);
            current_char = input[i];
            count = 1;
        }
    }
    index += sprintf(result.data + index, "%c%d", current_char, count);
    result.data[index] = '\0';
    result.size = index;

    return result;
}

char *decompress(const char *input) {
    size_t output_size = BUFFER_SIZE;
    char *output = (char *)malloc(output_size);
    
    if (!output) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    size_t index = 0;
    for (size_t i = 0; i < strlen(input); i++) {
        char current_char = input[i];
        i++;
        int count = 0;

        while (i < strlen(input) && isdigit(input[i])) {
            count = count * 10 + (input[i] - '0');
            i++;
        }

        for (int j = 0; j < count; j++) {
            if (index >= output_size - 1) {
                output_size *= 2;
                output = realloc(output, output_size);
                if (!output) {
                    fprintf(stderr, "Memory reallocation failed!\n");
                    exit(EXIT_FAILURE);
                }
            }
            output[index++] = current_char;
        }
        i--; // To correct the increment in the loop
    }
    output[index] = '\0';

    return output;
}

int main() {
    const char *original = "aaabbbbccddeeee";
    printf("Original: %s\n", original);

    CompressedData compressed = compress(original);
    printf("Compressed: %s\n", compressed.data);

    char *decompressed = decompress(compressed.data);
    printf("Decompressed: %s\n", decompressed);

    free(compressed.data);
    free(decompressed);
    
    return 0;
}