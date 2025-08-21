//Gemma-7B DATASET v1.0 Category: Alien Language Translator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

int main()
{
    char alien_text[] = "Tr'zk'zt kr'zt l'yl'oh x'zt'tn th'zd n'ukt'a g'zt't'r, cz't'k'h l'g'zt'n t'zn'c'k n'w'a'h g'zt't'r!";

    // Alien language translator
    char translated_text[200];
    translated_text[0] = '\0';

    for (int i = 0; alien_text[i] != '\0'; i++)
    {
        switch (alien_text[i])
        {
            case 't':
                translated_text[i] = 'A';
                break;
            case 'r':
                translated_text[i] = 'B';
                break;
            case 'k':
                translated_text[i] = 'C';
                break;
            case 'l':
                translated_text[i] = 'D';
                break;
            case 'x':
                translated_text[i] = 'E';
                break;
            case 'z':
                translated_text[i] = 'F';
                break;
            case 'g':
                translated_text[i] = 'G';
                break;
            case 'n':
                translated_text[i] = 'H';
                break;
            case 'u':
                translated_text[i] = 'I';
                break;
            case 'a':
                translated_text[i] = 'J';
                break;
            default:
                translated_text[i] = alien_text[i];
                break;
        }
    }

    printf("%s", translated_text);

    return 0;
}