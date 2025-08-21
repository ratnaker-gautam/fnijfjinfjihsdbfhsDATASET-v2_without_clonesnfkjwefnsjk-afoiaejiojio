//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compress(const char* input, char* output) {
    int count;
    size_t length = strlen(input);
    int j = 0;

    for (size_t i = 0; i < length; i++) {
        // Count occurrences of the same character
        count = 1;
        while (i < length - 1 && input[i] == input[i + 1]) {
            count++;
            i++;
        }
        // Store the character and its count
        output[j++] = input[i];
        j += sprintf(output + j, "%d", count);  // Append the count into output
    }
    output[j] = '\0';  // Null-terminate the output string
}

void save_to_file(const char* filename, const char* data) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file %s for writing\n", filename);
        exit(EXIT_FAILURE);
    }
    
    fprintf(file, "%s\n", data);
    fclose(file);
}

int main() {
    char input[1024], output[2048];  // assuming input size is reasonable
    char filename[256];

    printf("Enter a string to compress: ");
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }
    
    // Remove newline character from input if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Compress the input
    compress(input, output);

    // Prompt user for filename to save the compressed output
    printf("Enter filename to save compressed output: ");
    if (scanf("%255s", filename) != 1) {
        fprintf(stderr, "Error reading filename.\n");
        return EXIT_FAILURE;
    }

    // Save output to file
    save_to_file(filename, output);
    printf("Compressed output: %s\n", output);
    printf("Compressed data saved to %s\n", filename);

    return EXIT_SUCCESS;
}