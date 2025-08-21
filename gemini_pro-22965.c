//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Morse code table
char *morse_table[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..", "-----"
};

// Convert a character to Morse code
char *char_to_morse(char c) {
    if (c >= 'A' && c <= 'Z') {
        c += 32; // Convert to lowercase
    }
    int index = c - 'a';
    if (index < 0 || index > 25) {
        return ""; // Invalid character
    }
    return morse_table[index];
}

// Convert a string to Morse code
char *string_to_morse(char *str) {
    int len = strlen(str);
    char *morse_code = malloc(len * 5 + 1); // 5 characters per letter plus spaces
    int i;
    int index = 0;
    for (i = 0; i < len; i++) {
        char *code = char_to_morse(str[i]);
        strcat(morse_code, code);
        strcat(morse_code, " ");
        index += strlen(code) + 1;
    }
    morse_code[index - 1] = '\0'; // Remove the last space
    return morse_code;
}

// Print Morse code
void print_morse(char *morse_code) {
    int len = strlen(morse_code);
    int i;
    for (i = 0; i < len; i++) {
        if (morse_code[i] == ' ') {
            printf(" ");
        } else if (morse_code[i] == '.') {
            printf("·"); // Use a filled circle for the dot
        } else if (morse_code[i] == '-') {
            printf("-");
        }
    }
    printf("\n");
}

// Main function
int main() {
    char *str = "Hello, world!";
    char *morse_code = string_to_morse(str);
    printf("%s\n", str);
    print_morse(morse_code);
    free(morse_code);
    return 0;
}