//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: active
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024
#define MAX_OUTPUT_SIZE 1024

// Function to convert binary to text
void binary_to_text(uint8_t* binary, int length, char* text) {
    int i, j;
    for (i = 0; i < length; i++) {
        for (j = 0; j < 8; j++) {
            text[i * 8 + j] = (binary[i] & (1 << j)) ? '1' : '0';
        }
    }
}

// Function to convert text to binary
void text_to_binary(char* text, int length, uint8_t* binary) {
    int i, j;
    for (i = 0; i < length; i++) {
        for (j = 0; j < 8; j++) {
            binary[i * 8 + j] = (text[i] == '1') ? (1 << j) : 0;
        }
    }
}

int main() {
    uint8_t binary[MAX_INPUT_SIZE];
    char text[MAX_INPUT_SIZE];
    int length;

    // Read binary data from input file
    FILE* file = fopen("input.bin", "rb");
    if (file == NULL) {
        perror("Error opening input file");
        return 1;
    }
    fread(binary, 1, MAX_INPUT_SIZE, file);
    length = ftell(file);
    fclose(file);

    // Convert binary to text
    char text_buffer[MAX_OUTPUT_SIZE];
    binary_to_text(binary, length, text_buffer);
    printf("Binary data converted to text: %s\n", text_buffer);

    // Read text data from input file
    file = fopen("input.txt", "rb");
    if (file == NULL) {
        perror("Error opening input file");
        return 1;
    }
    fread(text, 1, MAX_INPUT_SIZE, file);
    length = ftell(file);
    fclose(file);

    // Convert text to binary
    uint8_t binary_buffer[MAX_INPUT_SIZE];
    text_to_binary(text, length, binary_buffer);
    printf("Text data converted to binary: %s\n", binary_buffer);

    return 0;
}