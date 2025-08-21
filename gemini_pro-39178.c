//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Morse code table
char *morse_table[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--..", "---.", "----", "..--",
    "-....", "--...", "---..", ".-.-.-", "--..--", ".-.-.", "---.", ".-.-",
    "-...-", "-.--", "-.-.-", "--.."
};

// Convert a character to Morse code
char *char_to_morse(char c) {
    int index = c - 'a';
    if (index < 0 || index > 25) {
        return NULL;
    }
    return morse_table[index];
}

// Convert a string to Morse code
char *string_to_morse(char *str) {
    int len = strlen(str);
    char *morse_code = malloc(len * 4 + 1);
    if (morse_code == NULL) {
        return NULL;
    }
    int i;
    int j = 0;
    for (i = 0; i < len; i++) {
        char *morse = char_to_morse(str[i]);
        if (morse == NULL) {
            free(morse_code);
            return NULL;
        }
        strcpy(morse_code + j, morse);
        j += strlen(morse);
        strcat(morse_code + j, " ");
        j++;
    }
    morse_code[j] = '\0';
    return morse_code;
}

// Main function
int main() {
    char *str = "hello world";
    char *morse_code = string_to_morse(str);
    if (morse_code == NULL) {
        printf("Error converting string to Morse code\n");
        return 1;
    }
    printf("Morse code: %s\n", morse_code);
    free(morse_code);
    return 0;
}