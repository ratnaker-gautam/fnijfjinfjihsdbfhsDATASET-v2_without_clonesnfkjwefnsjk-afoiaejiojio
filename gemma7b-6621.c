//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: unmistakable
#include <stdio.h>
#include <string.h>

#define MorseCodeTableSize 34

typedef struct MorseCodeTable
{
    char letter;
    char code[4];
} MorseCodeTableEntry;

MorseCodeTableEntry MorseCodeTable[MorseCodeTableSize] =
{
    {'A', "-.-", "-..", "."},
    {'B', "-...", "..", "."},
    {'C', "-..", "..", "."},
    {'D', ".", "....", "."},
    {'E', ".", "..", "."},
    {'F', "..-.", "..", "."},
    {'G', "--.", "--", "."},
    {'H', "....", "..", "."},
    {'I', "..", "", "."},
    {'J', ".---", "..", "."},
    {'K', "-.-", "", "."},
    {'L', ".-..", "..", "."},
    {'M', "--", "", "."},
    {'N', "-.", "", "."},
    {'O', "---", "", "."},
    {'P', ".--.", "..", "."},
    {'Q', "--.-", "..", "."},
    {'R', ".-.", "..", "."},
    {'S', "...", "..", "."},
    {'T', "-", "", "."},
    {'U', "..-", "..", "."},
    {'V', "...-", "..", "."},
    {'W', ".--", "..", "."},
    {'X', "-..-", "..", "."},
    {'Y', "-.--", "..", "."},
    {'Z', "--.", "..", "."}
};

int main()
{
    char text[] = "HELLO WORLD";
    char morseCode[256];

    printf("Original text: %s\n", text);

    ConvertTextToMorseCode(text, morseCode);

    printf("Morse code: %s\n", morseCode);

    return 0;
}

void ConvertTextToMorseCode(char *text, char *morseCode)
{
    int i, j, k;
    char letter;

    for (i = 0; text[i] != '\0'; i++)
    {
        letter = text[i];

        for (j = 0; j < MorseCodeTableSize; j++)
        {
            if (MorseCodeTable[j].letter == letter)
            {
                for (k = 0; k < 4; k++)
                {
                    morseCode[i * 4 + k] = MorseCodeTable[j].code[k];
                }
            }
        }
    }
}