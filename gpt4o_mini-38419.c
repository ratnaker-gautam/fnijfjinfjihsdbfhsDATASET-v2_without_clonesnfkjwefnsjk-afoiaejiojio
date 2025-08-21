//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: safe
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 256

// Morse code mappings for letters, numbers, and common punctuation
const char *morse_code[] = {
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
    "--..", // Z
    "-----", // 0
    ".----", // 1
    "..---", // 2
    "...--", // 3
    "....-", // 4
    ".....", // 5
    "-....", // 6
    "--...", // 7
    "---..", // 8
    "----.", // 9
    ".-.-.-", // .
    "--..--", // ,
    "..--..", // ?
    ".----.", // '
    "-..-.",  // /
    "-.--.",  // (
    "-.--.-", // )
    ".-...",  // &
    "---...", // :
    "-.-.-.", // ;
    "-...-", // =
    ".-..-.", // "
    ".--.-.", // @
};

void print_morse(const char *morse) {
    printf("%s ", morse);
}

void convert_to_morse(const char *input) {
    for (int i = 0; input[i] != '\0'; i++) {
        char ch = toupper(input[i]);
        
        if (ch >= 'A' && ch <= 'Z') {
            print_morse(morse_code[ch - 'A']);
        } else if (ch >= '0' && ch <= '9') {
            print_morse(morse_code[ch - '0' + 26]); // Offset for numbers
        } else {
            switch (ch) {
                case '.': print_morse(morse_code[36]); break; // .
                case ',': print_morse(morse_code[37]); break; // ,
                case '?': print_morse(morse_code[38]); break; // ?
                case '\'': print_morse(morse_code[39]); break; // '
                case '/': print_morse(morse_code[40]); break; // /
                case '(': print_morse(morse_code[41]); break; // (
                case ')': print_morse(morse_code[42]); break; // )
                case '&': print_morse(morse_code[43]); break; // &
                case ':': print_morse(morse_code[44]); break; // :
                case ';': print_morse(morse_code[45]); break; // ;
                case '=': print_morse(morse_code[46]); break; // =
                case '"': print_morse(morse_code[47]); break; // "
                case '@': print_morse(morse_code[48]); break; // @
                default: break; // Ignore unsupported characters
            }
        }
        // Space between letters
        if (input[i + 1] != '\0') {
            printf(" ");
        }
    }
    printf("\n");
}

int main() {
    char input[MAX_INPUT];

    printf("Welcome to the Morse Code Converter!\n");
    printf("Please enter the text (max %d characters): ", MAX_INPUT - 1);
    
    if (fgets(input, MAX_INPUT, stdin) != NULL) {
        // Remove newline character from the input if present
        input[strcspn(input, "\n")] = 0;
        
        printf("Morse Code Output:\n");
        convert_to_morse(input);
    } else {
        fprintf(stderr, "Error: Unable to read input.\n");
        return 1;
    }

    return 0;
}