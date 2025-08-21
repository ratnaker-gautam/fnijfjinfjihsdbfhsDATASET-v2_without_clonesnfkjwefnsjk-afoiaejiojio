//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare the Morse code dictionary
char *morse_code[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..", "-....", "--...", "---..", "----.", "-----", "|", " "
};

// Declare the alphabet
char *alphabet = "abcdefghijklmnopqrstuvwxyz1234567890";

// Convert a character to Morse code
char *to_morse(char c) {
    int index = strchr(alphabet, c) - alphabet;
    return morse_code[index];
}

// Convert a string to Morse code
char *to_morse_string(char *str) {
    char *morse_code = malloc(strlen(str) * 5); // Allocate enough space for the Morse code
    int index = 0;
    for (int i = 0; i < strlen(str); i++) {
        char c = str[i];
        if (c >= 'a' && c <= 'z') {
            c -= 32; // Convert lowercase letters to uppercase
        }
        strcat(morse_code, to_morse(c));
        strcat(morse_code, " ");
    }
    return morse_code;
}

// Print the Morse code for a string
void print_morse(char *str) {
    char *morse_code = to_morse_string(str);
    printf("%s\n", morse_code);
    free(morse_code);
}

// The main function
int main() {
    // Get the input string
    char str[100];
    printf("Enter a string to convert to Morse code: ");
    fgets(str, 100, stdin);

    // Print the Morse code
    print_morse(str);

    return 0;
}