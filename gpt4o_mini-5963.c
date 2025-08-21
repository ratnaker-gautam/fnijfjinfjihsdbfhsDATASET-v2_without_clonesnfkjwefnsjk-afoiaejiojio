//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: lively
#include <stdio.h>
#include <string.h>

void compress(char *input, char *output) {
    int count, i, j = 0;

    for (i = 0; i < strlen(input); i++) {
        count = 1;

        // Count occurrences of the current character
        while (i < strlen(input) - 1 && input[i] == input[i + 1]) {
            count++;
            i++;
        }

        // Store the character and its count into the output
        output[j++] = input[i]; // Store the character
        output[j++] = count + '0'; // Store count as a character
    }
    output[j] = '\0'; // Null-terminate the output string
}

void decompress(char *input, char *output) {
    int i, j = 0, count;

    for (i = 0; i < strlen(input); i += 2) {
        // Read the character and its count
        char ch = input[i];
        count = input[i + 1] - '0'; // Convert char digit to int
        
        // Write that character 'count' times into output
        for (int k = 0; k < count; k++) {
            output[j++] = ch;
        }
    }
    output[j] = '\0'; // Null-terminate the output string
}

int main() {
    char input[256], compressed[512], decompressed[256];

    // Fun introductory message
    printf("Welcome to the RLE Compression Funhouse!\n");
    
    // Get user input
    printf("Enter a string to compress: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if it's read by fgets
    input[strcspn(input, "\n")] = 0;

    // Compress the input string
    compress(input, compressed);
    printf("Compressed String: %s\n", compressed);
    
    // Decompress the string for verification
    decompress(compressed, decompressed);
    printf("Decompressed String: %s\n", decompressed);
    
    // Ensure everything went well
    if (strcmp(input, decompressed) == 0) {
        printf("Compression and decompression successful! 🎉\n");
    } else {
        printf("Oops! Something went wrong...\n");
    }

    return 0;
}