//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compress(const char *input, char *output) {
    int count;
    int i = 0;
    int j = 0;
    
    while (input[i]) {
        count = 1;

        // Count consecutive characters
        while (input[i] == input[i + 1]) {
            count++;
            i++;
        }

        // Store the character and its count in the output
        output[j++] = input[i];
        j += snprintf(output + j, sizeof(output) - j, "%d", count);
        i++;
    }
    output[j] = '\0'; // Null-terminate the output string
}

void decompress(const char *input, char *output) {
    int i = 0;
    int j = 0;

    while (input[i]) {
        char ch = input[i++];
        char countStr[10];
        int countIndex = 0;

        // Extract count as a string
        while (input[i] >= '0' && input[i] <= '9') {
            countStr[countIndex++] = input[i++];
        }
        countStr[countIndex] = '\0';

        // Convert count string to integer
        int count = atoi(countStr);

        // Append the character 'count' times to output
        for (int k = 0; k < count; k++) {
            output[j++] = ch;
        }
    }
    output[j] = '\0'; // Null-terminate the output string
}

int main() {
    char input[100];
    char compressed[200];
    char decompressed[100];

    printf("Enter a string to compress: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character

    compress(input, compressed);
    printf("Compressed: %s\n", compressed);

    decompress(compressed, decompressed);
    printf("Decompressed: %s\n", decompressed);

    return 0;
}