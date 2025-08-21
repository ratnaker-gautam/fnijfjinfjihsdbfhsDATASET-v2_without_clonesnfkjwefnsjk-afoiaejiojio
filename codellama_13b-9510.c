//Code Llama-13B DATASET v1.0 Category: Text to Morse code conversion ; Style: Romeo and Juliet
/*
* C Text to Morse Code Conversion Program
* in a Romeo and Juliet style
*/

#include <stdio.h>
#include <string.h>

#define MAX_LEN 100

// Morse code for each character
char *morse_code[] = {
    "-----",
    ".----",
    "..---",
    "...--",
    "....-",
    ".....",
    "-....",
    "--...",
    "---..",
    "----.",
    ".-.-.-",
    "--..--",
    "..--..",
    ".----.",
    "-.-.--",
    "-..---",
    ".-..-.",
    "--..--",
    "-.--.",
    "-.--.-",
    "-...-",
    "-..-.",
    "-.--",
    "-..-",
    ".",
    "..-.",
    "--.",
    "....",
    "..",
    ".---",
    "-.-",
    ".-..",
    "--",
    "-.",
    "---",
    ".--.",
    "--.-",
    ".-.",
    "...",
    "-",
    "..-",
    "...-",
    ".--",
    "-..-",
    "-.--",
    "--.."
};

int main() {
    char text[MAX_LEN];
    char morse[MAX_LEN];

    printf("Enter a message: ");
    fgets(text, MAX_LEN, stdin);

    // Convert text to morse code
    for (int i = 0; text[i] != '\0'; i++) {
        char c = text[i];
        if (c >= 'A' && c <= 'Z') {
            strcat(morse, morse_code[c - 'A']);
        } else if (c >= 'a' && c <= 'z') {
            strcat(morse, morse_code[c - 'a']);
        } else if (c == ' ') {
            strcat(morse, " ");
        } else {
            strcat(morse, "");
        }
    }

    printf("Morse code: %s\n", morse);

    return 0;
}