//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 1000
#define MAX_COMPRESSED 1000

typedef struct {
    char character;
    int count;
} CharCount;

// Act I: The Input Scene
void enter_text(char *input) {
    printf("Enter your text (up to %d characters): ", MAX_INPUT);
    fgets(input, MAX_INPUT, stdin);
}

// Act II: The Compression Scene
void compress_text(const char *input, CharCount *compressed, int *compressed_size) {
    int length = strlen(input);
    int index = 0;

    for (int i = 0; i < length; i++) {
        if (input[i] != '\n') { // ignore newline character
            if (index == 0 || compressed[index - 1].character != input[i]) {
                compressed[index].character = input[i];
                compressed[index].count = 1;
                index++;
            } else {
                compressed[index - 1].count++;
            }
        }
    }
    
    *compressed_size = index;
}

// Act III: The Output Scene
void print_compressed(const CharCount *compressed, int compressed_size) {
    printf("Compressed representation:\n");
    for (int i = 0; i < compressed_size; i++) {
        printf("%c%d", compressed[i].character, compressed[i].count);
    }
    printf("\n");
}

// Act IV: The Uncompression Scene
void uncompress_text(const CharCount *compressed, int compressed_size, char *uncompressed) {
    int index = 0;
    for (int i = 0; i < compressed_size; i++) {
        for (int j = 0; j < compressed[i].count; j++) {
            uncompressed[index++] = compressed[i].character;
        }
    }
    uncompressed[index] = '\0'; // Null-terminate the string
}

// The Final Act: The Main Stage
int main() {
    char input[MAX_INPUT];
    CharCount compressed[MAX_COMPRESSED];
    int compressed_size = 0;

    // Enter the text
    enter_text(input);
    
    // Compress the text
    compress_text(input, compressed, &compressed_size);
    
    // Print the compressed text
    print_compressed(compressed, compressed_size);

    // Prepare for uncompression
    char uncompressed[MAX_INPUT];
    
    // Uncompress the text
    uncompress_text(compressed, compressed_size, uncompressed);
    
    // Print the uncompressed text
    printf("Uncompressed text:\n%s\n", uncompressed);

    return 0;
}