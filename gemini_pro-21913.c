//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Knuth's MIX style:
#define OUTREG  '$'
#define INREG   '@'

// Morse code table:
const char MORSE_TABLE[][6] = {
    { 'A', '.-' },
    { 'B', '-...' },
    { 'C', '-.-.' },
    { 'D', '-..' },
    { 'E', '.' },
    { 'F', '..-' },
    { 'G', '--.' },
    { 'H', '....' },
    { 'I', '..' },
    { 'J', '.---' },
    { 'K', '-.-' },
    { 'L', '.-..' },
    { 'M', '--' },
    { 'N', '-.' },
    { 'O', '---' },
    { 'P', '.--.' },
    { 'Q', '--.-' },
    { 'R', '.-.' },
    { 'S', '...' },
    { 'T', '-' },
    { 'U', '..-' },
    { 'V', '...-.' },
    { 'W', '.--' },
    { 'X', '-..-.' },
    { 'Y', '-.--' },
    { 'Z', '--..' },
    { '0', '-----' },
    { '1', '.----' },
    { '2', '..---' },
    { '3', '...--' },
    { '4', '....-' },
    { '5', '.....' },
    { '6', '-....' },
    { '7', '--...' },
    { '8', '---..' },
    { '9', '----.' },
    { ' ', ' ' }
};

// Convert a character to Morse code.
void char_to_morse(char c, char *morse)
{
    int i;

    // Search for the character in the Morse code table.
    for (i = 0; i < sizeof(MORSE_TABLE) / sizeof(MORSE_TABLE[0]); i++) {
        if (MORSE_TABLE[i][0] == c) {
            strcpy(morse, MORSE_TABLE[i][1]);
            return;
        }
    }

    // Character not found in the Morse code table.
    strcpy(morse, "");
}

// Convert a string to Morse code.
void string_to_morse(char *str, char *morse)
{
    int i;

    // Convert each character in the string to Morse code.
    for (i = 0; str[i] != '\0'; i++) {
        char_to_morse(str[i], morse);
        strcat(morse, " ");
    }
}

// Main program.
int main(void)
{
    char str[] = "HELLO WORLD";
    char morse[1024];

    // Convert the string to Morse code.
    string_to_morse(str, morse);

    // Print the Morse code.
    printf("%s", morse);

    return 0;
}