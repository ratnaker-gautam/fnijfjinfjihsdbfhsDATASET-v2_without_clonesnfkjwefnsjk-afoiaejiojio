//Gemma-7B DATASET v1.0 Category: Alien Language Translator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char alien_symbols[] = { '����', 'Ⰵ⬜', 'ⰅⅭ', 'ⰅⅭ', 'ⰅⅭ' };

void alien_translator(char *source, char *destination)
{
    int i, j, k, l, m, n, source_length, destination_length;

    source_length = strlen(source);
    destination_length = source_length * 2;

    destination = malloc(destination_length);

    for (i = 0; i < source_length; i++)
    {
        switch (source[i])
        {
            case 'a':
                destination[k] = alien_symbols[0];
                break;
            case 'b':
                destination[k] = alien_symbols[1];
                break;
            case 'c':
                destination[k] = alien_symbols[2];
                break;
            case 'd':
                destination[k] = alien_symbols[3];
                break;
            case 'e':
                destination[k] = alien_symbols[4];
                break;
            default:
                destination[k] = source[i];
                break;
        }

        k++;
    }

    destination[k] = '\0';

    printf("%s\n", destination);
}

int main()
{
    char *source, *destination;

    source = "Hello, world!";

    alien_translator(source, destination);

    printf("%s\n", destination);

    free(destination);

    return 0;
}