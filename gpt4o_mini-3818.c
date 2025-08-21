//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compress(const char *input, char *output) {
    int count;
    int i, o = 0;
    
    for (i = 0; i < strlen(input); i++) {
        // Count occurrences of the current character 
        count = 1;
        while (i + 1 < strlen(input) && input[i] == input[i + 1]) {
            count++;
            i++;
        }
        
        // Format: <character><count>
        output[o++] = input[i];
        output[o++] = '0' + count; // Convert count to character

        // Optionally make sure output is null-terminated, in case of overflow we can't handle it here.
        output[o] = '\0'; 
    }
}

void decompress(const char *input, char *output) {
    int i, o = 0;
    
    for (i = 0; i < strlen(input); i += 2) {
        char ch = input[i];
        int count = input[i + 1] - '0'; // Convert char back to int
        
        // Append 'ch' count number of times to output 
        for (int j = 0; j < count; j++) {
            output[o++] = ch;
        }
    }
    
    // Null terminate the output string
    output[o] = '\0';
}

int main() {
    char input[100];
    char compressed[200];
    char decompressed[100];

    // Get user input
    printf("Enter a string to compress: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline if any

    // Compression 
    compress(input, compressed);
    printf("Compressed: %s\n", compressed);
    
    // Decompression 
    decompress(compressed, decompressed);
    printf("Decompressed: %s\n", decompressed);

    return 0;
}