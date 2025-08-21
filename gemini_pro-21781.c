//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Morse code table
char *morse_table[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..", "-.-.-", "-...-", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----.", "-----"
};

// Function to convert a character to Morse code
char *char_to_morse(char c) {
    int index = c - 'A';
    if (index >= 0 && index < 26) {
        return morse_table[index];
    } else {
        return NULL;
    }
}

// Function to convert a string to Morse code
char *string_to_morse(char *str) {
    int len = strlen(str);
    char *morse_str = malloc(len * 5 + 1);  // Maximum 5 characters per character in Morse code
    int i, j, k = 0;
    for (i = 0; i < len; i++) {
        char *morse_char = char_to_morse(str[i]);
        if (morse_char != NULL) {
            for (j = 0; j < strlen(morse_char); j++) {
                morse_str[k++] = morse_char[j];
                morse_str[k++] = ' ';  // Add a space between characters in Morse code
            }
        }
    }
    morse_str[k] = '\0';  // Null-terminate the string
    return morse_str;
}

// Main function
int main() {
    char *str = "HELLO WORLD";
    char *morse_str = string_to_morse(str);
    printf("Original string: %s\n", str);
    printf("Morse code: %s\n", morse_str);
    free(morse_str);
    
    char input[100];
    printf("Enter a string (or EOF to quit): ");
    while (gets(input) != NULL) {
        char *morse_str = string_to_morse(input);
        printf("Morse code: %s\n", morse_str);
        free(morse_str);
        printf("Enter a string (or EOF to quit): ");
    }
    
    return 0;
}