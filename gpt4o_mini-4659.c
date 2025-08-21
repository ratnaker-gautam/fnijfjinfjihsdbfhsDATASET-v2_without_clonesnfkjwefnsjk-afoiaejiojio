//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compress(const char *input, char *output) {
    int count;
    int index = 0;
    int length = strlen(input);

    for (int i = 0; i < length; i++) {
        count = 1;
        while (i + 1 < length && input[i] == input[i + 1]) {
            count++;
            i++;
        }
        output[index++] = input[i];
        output[index++] = count + '0'; // Convert count to character
    }
    output[index] = '\0'; // Null-terminate the output string
}

void decompress(const char *input, char *output) {
    int index = 0;
    int length = strlen(input);

    for (int i = 0; i < length; i += 2) {
        char ch = input[i];
        int count = input[i + 1] - '0'; // Convert character back to integer
        for (int j = 0; j < count; j++) {
            output[index++] = ch;
        }
    }
    output[index] = '\0'; // Null-terminate the output string
}

int main() {
    char input[256];
    char compressed[512];
    char decompressed[256];

    printf("Enter a string to compress: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    compress(input, compressed);
    printf("Compressed: %s\n", compressed);

    decompress(compressed, decompressed);
    printf("Decompressed: %s\n", decompressed);

    return 0;
}