//Gemma-7B DATASET v1.0 Category: Alien Language Translator ; Style: multivariable
#include <stdio.h>
#include <string.h>

int main()
{
    char alien_text[] = "Skreeeeelka ack'nak skreeeeeelka, zork quooz quooz!";
    char translation[1000];
    int i = 0;

    printf("Original alien text: %s\n", alien_text);

    for (i = 0; alien_text[i] != '\0'; i++)
    {
        switch (alien_text[i])
        {
            case 'a':
            case 'A':
                translation[i] = 'H';
                break;
            case 'e':
            case 'E':
                translation[i] = 'T';
                break;
            case 'i':
            case 'I':
                translation[i] = 'S';
                break;
            case 'o':
            case 'O':
                translation[i] = 'N';
                break;
            case 'r':
            case 'R':
                translation[i] = 'C';
                break;
            case 't':
            case 'T':
                translation[i] = 'F';
                break;
            case 'u':
            case 'U':
                translation[i] = 'A';
                break;
            default:
                translation[i] = alien_text[i];
                break;
        }
    }

    printf("Translation: %s\n", translation);

    return 0;
}