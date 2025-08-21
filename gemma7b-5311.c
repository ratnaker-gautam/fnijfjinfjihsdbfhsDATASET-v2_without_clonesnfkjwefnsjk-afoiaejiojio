//Gemma-7B DATASET v1.0 Category: Spell checking ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char str1[] = "Romeo and Juliet";
    char str2[] = "Tybalt and Mercutio";
    char str3[] = "Montague and Capulet";

    int i = 0;
    int j = 0;
    int k = 0;

    while (str1[i] != '\0')
    {
        char letter = str1[i];

        switch (letter)
        {
            case 'a':
            case 'e':
            case 'i':
            case 'o':
            case 'u':
                str1[i] = 'a';
                break;
            default:
                break;
        }

        i++;
    }

    while (str2[j] != '\0')
    {
        char letter = str2[j];

        switch (letter)
        {
            case 'a':
            case 'e':
            case 'i':
            case 'o':
            case 'u':
                str2[j] = 'a';
                break;
            default:
                break;
        }

        j++;
    }

    while (str3[k] != '\0')
    {
        char letter = str3[k];

        switch (letter)
        {
            case 'a':
            case 'e':
            case 'i':
            case 'o':
            case 'u':
                str3[k] = 'a';
                break;
            default:
                break;
        }

        k++;
    }

    printf("Romeo and Juliet:\n%s\n", str1);
    printf("Tybalt and Mercutio:\n%s\n", str2);
    printf("Montague and Capulet:\n%s\n", str3);

    return 0;
}