//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: thoughtful
// A symphony of Morse code conversion
#include <stdio.h>
#include <string.h>

char morse_code[26][4] = {
    {'.---', '-..', '--.', '---'},
    {'.', '..---', '-..', '---'},
    {'.---.', '-.-', '.-..', '---'},
    {'.---', '-.', '.-', '---'},
    {'.---.', '-..', '.-.', '---'},
    {'-.', '....', '..', '---'},
    {'-.--.', '.-', '..-', '---'},
    {'-.--', '.-.', '..-', '---'},
    {'.', '...', '-..', '---'},
    {'.---.', '-.-', '.-.', '---'},
    {'-..', '---', '.-.', '---'},
    {'.---', '-.', '.-', '---'},
    {'-.--', '.-.', '..-', '---'},
    {'.---.', '-..', '.-.', '---'},
    {'-.--', '.-', '..-', '---'},
    {'.', '...', '-..', '---'},
    {'-..', '---', '.-.', '---'},
    {'.---', '-..', '--.', '---'}
};

int main()
{
    char message[] = "HELLO, WORLD!";
    int i = 0;

    printf("Original message: %s\n", message);

    for (i = 0; message[i] != '\0'; i++)
    {
        char letter = message[i];

        switch (letter)
        {
            case 'a':
            case 'A':
                printf("Morse code: %s\n", morse_code[0][0]);
                break;
            case 'b':
            case 'B':
                printf("Morse code: %s\n", morse_code[0][1]);
                break;
            case 'c':
            case 'C':
                printf("Morse code: %s\n", morse_code[0][2]);
                break;
            // Add remaining cases...
        }
    }

    printf("\nConverted message: ");

    for (i = 0; message[i] != '\0'; i++)
    {
        char letter = message[i];

        switch (letter)
        {
            case 'a':
            case 'A':
                printf(".--- ");
                break;
            case 'b':
            case 'B':
                printf("-.. ");
                break;
            case 'c':
            case 'C':
                printf("--. ");
                break;
            // Add remaining cases...
        }
    }

    printf("\n");

    return 0;
}