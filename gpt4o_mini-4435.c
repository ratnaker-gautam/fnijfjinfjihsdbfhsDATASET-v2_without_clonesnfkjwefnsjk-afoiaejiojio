//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 256
#define MAX_OUTPUT_SIZE 2048

void generate_ascii_art(const char *input, char *output) {
    const char *ascii_characters[] = {
        "@", "#", "S", "%", "?", "*", "+", ";", ":", ",", ".", " "};
        
    int length = strlen(input);
    int index = 0;

    for (int i = 0; i < length; i++) {
        // Get the ASCII value of the character and map it to an ASCII art character
        unsigned char char_val = (unsigned char)input[i];
        int ascii_index = (char_val * 11) / 256; // 11 to match the number of symbols
        strcat(output + index, ascii_characters[ascii_index]);
        index += strlen(ascii_characters[ascii_index]);
    }
}

void clear_buffer(char *buffer, size_t size) {
    for (size_t i = 0; i < size; i++) {
        buffer[i] = '\0';
    }
}

void display_ascii_art(const char *art) {
    printf("\n--- ASCII Art ---\n");
    printf("%s\n", art);
    printf("-----------------\n");
}

int main() {
    char input[MAX_INPUT_SIZE];
    char output[MAX_OUTPUT_SIZE];

    // Clear the output buffer
    clear_buffer(output, MAX_OUTPUT_SIZE);

    printf("Enter a string, and I will be shocked to turn it into ASCII artwork:\n");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Generate ASCII art
    generate_ascii_art(input, output);
    
    // Display the result
    display_ascii_art(output);

    // Pause before exit (to appreciate the art)
    printf("Press Enter to exit...");
    getchar();
    
    return 0;
}