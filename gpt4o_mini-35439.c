//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compress(const char *input, char *output) {
    int count = 1;
    int outputIndex = 0;
    int length = strlen(input);

    for (int i = 0; i < length; i++) {
        if (input[i] == input[i + 1]) {
            count++;
        } else {
            outputIndex += sprintf(&output[outputIndex], "%d%c", count, input[i]);
            count = 1;
        }
    }
}

void decompress(const char *input, char *output) {
    int outputIndex = 0;
    
    for (int i = 0; i < strlen(input); i++) {
        if (isdigit(input[i])) {
            int count = input[i] - '0';
            // Handle multi-digit counts
            while (isdigit(input[i + 1])) {
                count = count * 10 + (input[i + 1] - '0');
                i++;
            }
            for (int j = 0; j < count; j++) {
                output[outputIndex++] = input[i + 1];  // Character to repeat
            }
            i++;  // Move to next character
        }
    }
    output[outputIndex] = '\0';  // Null-terminate the output string
}

int main() {
    char input[256];
    char compressed[512];
    char decompressed[256];

    // Example input for compression
    printf("Enter a string to compress: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;  // Removing the newline character

    // Compression
    compress(input, compressed);
    printf("Compressed: %s\n", compressed);

    // Decompression
    decompress(compressed, decompressed);
    printf("Decompressed: %s\n", decompressed);

    // Validate if decompression matches input
    if (strcmp(input, decompressed) == 0) {
        printf("Decompression was successful!\n");
    } else {
        printf("Decompression failed.\n");
    }

    return 0;
}