//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1024
#define DOT '.'
#define DASH '-'
#define SPACE ' '

const char* morse_code[] = {
    ".-",   // A
    "-...", // B
    "-.-.", // C
    "-..",  // D
    ".",    // E
    "..-.", // F
    "--.",  // G
    "....", // H
    "..",   // I
    ".---", // J
    "-.-",  // K
    ".-..", // L
    "--",   // M
    "-.",   // N
    "---",  // O
    ".--.", // P
    "--.-", // Q
    ".-.",  // R
    "...",  // S
    "-",    // T
    "..-",  // U
    "...-", // V
    ".--",  // W
    "-..-", // X
    "-.--", // Y
    "--.."  // Z
};

const char* morse_numbers[] = {
    "-----", // 0
    ".----", // 1
    "..---", // 2
    "...--", // 3
    "....-", // 4
    ".....", // 5
    "-....", // 6
    "--...", // 7
    "---..", // 8
    "----."  // 9
};

void convert_to_morse(const char* input) {
    char* lower_case_input = malloc(strlen(input) + 1);
    if (!lower_case_input) {
        fprintf(stderr, "Memory allocation failure\n");
        exit(EXIT_FAILURE);
    }

    // Convert to lowercase
    for(size_t i = 0; input[i] != '\0'; ++i) {
        lower_case_input[i] = tolower(input[i]);
    }
    lower_case_input[strlen(input)] = '\0';

    printf("Morse Code:\n");
    
    for(size_t i = 0; lower_case_input[i] != '\0'; ++i) {
        if (lower_case_input[i] == SPACE) {
            printf("/ "); // Space between words
        } else if (isalpha(lower_case_input[i])) {
            int index = lower_case_input[i] - 'a';
            printf("%s ", morse_code[index]);
        } else if (isdigit(lower_case_input[i])) {
            int index = lower_case_input[i] - '0';
            printf("%s ", morse_numbers[index]);
        } else {
            fprintf(stderr, "Unsupported character '%c' skipped in conversion.\n", lower_case_input[i]);
        }
    }

    printf("\n");
    
    free(lower_case_input);
}

int main() {
    char input[MAX_INPUT_SIZE];

    printf("Enter a string to convert to Morse code (max %d characters):\n", MAX_INPUT_SIZE - 1);
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Failed to read input.\n");
        return EXIT_FAILURE;
    }

    // Remove newline at the end if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    convert_to_morse(input);

    return EXIT_SUCCESS;
}