//Code Llama-13B DATASET v1.0 Category: Text to Morse code conversion ; Style: introspective
/*
 * C Text to Morse Code Conversion Example Program
 *
 * This program takes a string of text as input and converts it to
 * Morse code using the International Morse Code Alphabet.
 */

#include <stdio.h>

#define MAX_LEN 100

int main() {
    char text[MAX_LEN];
    char morse_code[MAX_LEN];
    int i, j, k;

    // Get input from user
    printf("Enter a string of text: ");
    fgets(text, MAX_LEN, stdin);

    // Convert text to Morse code
    for (i = 0, j = 0, k = 0; text[i] != '\0'; i++) {
        switch (text[i]) {
            case 'A': morse_code[j++] = '.'; morse_code[j++] = '-'; break;
            case 'B': morse_code[j++] = '-'; morse_code[j++] = '.'; morse_code[j++] = '.'; morse_code[j++] = '.'; break;
            case 'C': morse_code[j++] = '-'; morse_code[j++] = '.'; morse_code[j++] = '-'; morse_code[j++] = '.'; break;
            case 'D': morse_code[j++] = '-'; morse_code[j++] = '.'; morse_code[j++] = '.'; break;
            case 'E': morse_code[j++] = '.'; break;
            case 'F': morse_code[j++] = '.'; morse_code[j++] = '.'; morse_code[j++] = '-'; morse_code[j++] = '.'; break;
            case 'G': morse_code[j++] = '-'; morse_code[j++] = '-'; morse_code[j++] = '.'; break;
            case 'H': morse_code[j++] = '.'; morse_code[j++] = '.'; morse_code[j++] = '.'; morse_code[j++] = '.'; break;
            case 'I': morse_code[j++] = '.'; morse_code[j++] = '.'; break;
            case 'J': morse_code[j++] = '.'; morse_code[j++] = '-'; morse_code[j++] = '-'; morse_code[j++] = '-'; break;
            case 'K': morse_code[j++] = '-'; morse_code[j++] = '.'; morse_code[j++] = '-'; break;
            case 'L': morse_code[j++] = '.'; morse_code[j++] = '-'; morse_code[j++] = '.'; morse_code[j++] = '.'; break;
            case 'M': morse_code[j++] = '-'; morse_code[j++] = '-'; break;
            case 'N': morse_code[j++] = '-'; morse_code[j++] = '.'; break;
            case 'O': morse_code[j++] = '-'; morse_code[j++] = '-'; morse_code[j++] = '-'; break;
            case 'P': morse_code[j++] = '.'; morse_code[j++] = '-'; morse_code[j++] = '-'; morse_code[j++] = '.'; break;
            case 'Q': morse_code[j++] = '-'; morse_code[j++] = '-'; morse_code[j++] = '.'; morse_code[j++] = '-'; break;
            case 'R': morse_code[j++] = '.'; morse_code[j++] = '-'; morse_code[j++] = '.'; break;
            case 'S': morse_code[j++] = '.'; morse_code[j++] = '.'; morse_code[j++] = '.'; break;
            case 'T': morse_code[j++] = '-'; break;
            case 'U': morse_code[j++] = '.'; morse_code[j++] = '-'; morse_code[j++] = '-'; break;
            case 'V': morse_code[j++] = '.'; morse_code[j++] = '.'; morse_code[j++] = '-'; break;
            case 'W': morse_code[j++] = '.'; morse_code[j++] = '-'; break;
            case 'X': morse_code[j++] = '-'; morse_code[j++] = '.'; morse_code[j++] = '.'; morse_code[j++] = '-'; break;
            case 'Y': morse_code[j++] = '-'; morse_code[j++] = '.'; morse_code[j++] = '-'; morse_code[j++] = '-'; break;
            case 'Z': morse_code[j++] = '-'; morse_code[j++] = '-'; morse_code[j++] = '.'; morse_code[j++] = '.'; break;
            default: break;
        }
    }

    // Print the converted Morse code
    printf("The Morse code for the given text is: ");
    for (i = 0; i < j; i++) {
        printf("%c", morse_code[i]);
    }

    return 0;
}