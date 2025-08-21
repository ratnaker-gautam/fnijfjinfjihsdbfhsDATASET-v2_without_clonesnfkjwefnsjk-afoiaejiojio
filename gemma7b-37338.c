//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: light-weight
#include <stdio.h>
#include <string.h>

char morse_code[26][4] = {
    {'.---', '-..---', '.-..', '--..'},
    {'.---', '-....', '-..', '---..'},
    {'.---', '....', '..---', '....--'},
    {'.---', '...-', '..-.', '--..'},
    {'.---', '-..', '---', '.---'},
    {'.---', '.-', '...---', '.-..'},
    {'-..---', '.-.--', '..--', '---.'},
    {'-..---', '.--.', '---.', '--..'},
    {'-.--', '---', '.--.', '--..'},
    {'-.--', '.-', '---', '.--..'},
    {'.', '-..', '---', '.-..'},
    {'.---', '-..', '---', '.---'},
    {'-.--', '.-', '---', '.--..'},
    {'-..---', '.--.', '---.', '--..'},
    {'.---', '....', '..---', '....--'},
    {'-..---', '.-.--', '..--', '---.'},
    {'.---', '.-', '...---', '.-..'}
};

int main()
{
    char text[] = "HELLO WORLD!";
    int i;

    printf("Original text: %s\n", text);

    for (i = 0; text[i] != '\0'; i++)
    {
        char letter = text[i];

        if (letter >= 'a' && letter <= 'z')
        {
            printf("%s ", morse_code[letter - 'a'][0]);
        }
        else if (letter >= 'A' && letter <= 'Z')
        {
            printf("%s ", morse_code[letter - 'A'][0]);
        }
        else
        {
            printf(". ");
        }
    }

    printf("\n");

    return 0;
}