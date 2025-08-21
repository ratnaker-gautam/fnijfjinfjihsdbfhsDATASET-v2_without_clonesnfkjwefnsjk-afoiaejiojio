//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Morse code table
char morse_code[][6] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--..", "-....", "--...", "---..",
    "----.", "-----", ".-.-.-", "..-..-", "..--..", "---...", ".-.--", "-.--.",
    "-.--.-", ".-....", "..-...", "...--", "....-", "...-.", "....-", ".-.-.",
    "--..--", "-....-", "--...--", "...-..-", "-.--.-.", "-.-.-.-", "-.--.--",
    "--.--.."
};

// Function to convert a character to Morse code
void char_to_morse(char c, char *morse_code_result) {
    int i;
    for (i = 0; i < 26; i++) {
        if (c == 'A' + i || c == 'a' + i) {
            strcpy(morse_code_result, morse_code[i]);
            return;
        }
    }
    for (i = 26; i < 52; i++) {
        if (c == '0' + i - 26) {
            strcpy(morse_code_result, morse_code[i]);
            return;
        }
    }
    if (c == ' ') {
        strcpy(morse_code_result, " ");
        return;
    }
    strcpy(morse_code_result, " ");
}

// Function to convert a string to Morse code
void string_to_morse(char *string, char *morse_code_result) {
    int i;
    char morse_code_temp[6];
    for (i = 0; string[i] != '\0'; i++) {
        char_to_morse(string[i], morse_code_temp);
        strcat(morse_code_result, morse_code_temp);
        strcat(morse_code_result, " ");
    }
}

// Main function
int main() {
    char string[] = "HELLO WORLD";
    char morse_code_result[1000];
    string_to_morse(string, morse_code_result);
    printf("%s", morse_code_result);
    return 0;
}