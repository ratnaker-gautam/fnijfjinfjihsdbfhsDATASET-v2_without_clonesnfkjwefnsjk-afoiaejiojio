//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The play's main characters
const char *romeo = "Romeo";
const char *juliet = "Juliet";

// The Morse code alphabet
const char *morse[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..", "---.", "----"
};

// Convert a character to Morse code
char *toMorse(char c) {
    int index = c - 'A';
    if (index < 0 || index >= 26) {
        return "";
    }
    return morse[index];
}

// Convert a string to Morse code
char *toMorseString(char *s) {
    int len = strlen(s);
    char *result = malloc(len * 4 + 1); // Each character can take up to 4 Morse code characters plus a space
    int index = 0;
    for (int i = 0; i < len; i++) {
        char *morseCode = toMorse(s[i]);
        strcat(result, morseCode);
        strcat(result, " ");
        index += strlen(morseCode) + 1;
    }
    result[index] = '\0';
    return result;
}

int main() {
    // The play's famous lines
    char *romeoLine = "But soft! what light through yonder window breaks?";
    char *julietLine = "O Romeo, Romeo! Wherefore art thou Romeo?";

    // Convert the lines to Morse code
    char *romeoMorse = toMorseString(romeoLine);
    char *julietMorse = toMorseString(julietLine);

    // Print the lines in Morse code
    printf("Romeo: %s\n", romeoMorse);
    printf("Juliet: %s\n", julietMorse);

    free(romeoMorse);
    free(julietMorse);
    return 0;
}