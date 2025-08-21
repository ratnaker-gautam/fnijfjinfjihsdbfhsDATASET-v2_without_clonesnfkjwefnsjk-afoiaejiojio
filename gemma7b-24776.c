//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: Romeo and Juliet
// Romeo and Juliet Morse Code Conversion

#include <stdio.h>
#include <string.h>

#define MORSE_CODE_TABLE "[.-.. --- .-. .-.. --- | ..---. .-.. --- | .---. .-.. --- | ---.. .-.. ---]"

char morse_code_table[25][4] = {
    {'.---', '-....', '.-..', '.'},
    {'..---', '-.-', '.-', '.'},
    {'...---', '-..-', '.-', '.'},
    {'....-', '-.--', '.-', '.'},
    {'..--', '-..', '.-', '.'},
    {'.---', '-....', '.-..', '.'},
    {'---.', '-.--', '.-', '.'},
    {'.--.', '-..', '.-', '.'},
    {'---', '-....', '.-..', '.'},
    {'-.--', '-..', '.-', '.'},
    {'---..', '-.--', '.-', '.'},
    {'.--', '-....', '.-..', '.'},
    {'..---', '-.-', '.-', '.'},
    {'...---', '-..-', '.-', '.'},
    {'....-', '-.--', '.-', '.'},
    {'.--', '-....', '.-..', '.'},
    {'---.', '-.--', '.-', '.'},
    {'.--.', '-..', '.-', '.'},
    {'---', '-....', '.-..', '.'},
    {'-.--', '-..', '.-', '.'},
    {'---..', '-.--', '.-', '.'},
    {'.---', '-....', '.-..', '.'}
};

int main()
{
    char message[] = "Romeo and Juliet";
    char converted_message[256];

    // Convert the message to Morse code
    for (int i = 0; i < strlen(message); i++)
    {
        char letter = message[i];
        int index = letter - 'a';
        sprintf(converted_message + i * 4, "%s ", morse_code_table[index]);
    }

    // Print the converted message
    printf("Morse code conversion:\n\n");
    printf("%s\n", converted_message);

    return 0;
}