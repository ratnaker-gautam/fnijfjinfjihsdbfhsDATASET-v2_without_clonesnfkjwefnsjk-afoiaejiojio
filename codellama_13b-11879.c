//Code Llama-13B DATASET v1.0 Category: Text to Morse code conversion ; Style: realistic
/*
 * Text to Morse code conversion example program in C
 *
 * Author: [Your Name]
 * Date: [Current Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100 // Maximum length of the input string
#define MAX_MORSE 100 // Maximum length of the output Morse code

// Define the Morse code characters
const char *morse_code[] = {
    ".-",
    "-...",
    "-.-.",
    "-..",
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

// Define the ASCII characters
const char *ascii_chars[] = {
    "A",
    "B",
    "C",
    "D",
    "E",
    "F",
    "G",
    "H",
    "I",
    "J",
    "K",
    "L",
    "M",
    "N",
    "O",
    "P",
    "Q",
    "R",
    "S",
    "T",
    "U",
    "V",
    "W",
    "X",
    "Y",
    "Z"
};

// Function to convert text to Morse code
void text_to_morse(char *text, char *morse) {
    int i, j, k;
    for (i = 0, j = 0, k = 0; i < strlen(text); i++, j++) {
        if (text[i] == ' ') {
            morse[j] = ' ';
            j++;
            continue;
        }
        for (k = 0; k < 26; k++) {
            if (text[i] == ascii_chars[k][0]) {
                strcpy(morse + j, morse_code[k]);
                j += strlen(morse_code[k]);
                break;
            }
        }
    }
    morse[j] = '\0';
}

int main() {
    char text[MAX_LEN], morse[MAX_MORSE];
    printf("Enter a text: ");
    fgets(text, MAX_LEN, stdin);
    text_to_morse(text, morse);
    printf("Morse code: %s\n", morse);
    return 0;
}