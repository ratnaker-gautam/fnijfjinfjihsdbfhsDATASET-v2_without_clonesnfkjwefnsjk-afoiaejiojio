//Gemma-7B DATASET v1.0 Category: Log analysis ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char str[1024] = "This is a string that will be analyzed.";
    int i = 0;
    int count = 0;
    int vowels_count = 0;
    int consonants_count = 0;
    char ch;

    for (i = 0; str[i] != '\0'; i++)
    {
        ch = str[i];

        if (ch >= 'a' && ch <= 'z')
        {
            consonants_count++;
        }
        else if (ch >= 'A' && ch <= 'Z')
        {
            consonants_count++;
        }
        else if (ch >= '0' && ch <= '9')
        {
            count++;
        }
        else if (ch == ' ')
        {
            count++;
        }
        else if (ch == '.')
        {
            count++;
        }

        if (ch >= 'a' && ch <= 'z')
        {
            vowels_count++;
        }
        else if (ch >= 'A' && ch <= 'Z')
        {
            vowels_count++;
        }
    }

    printf("Total characters: %d\n", count);
    printf("Total vowels: %d\n", vowels_count);
    printf("Total consonants: %d\n", consonants_count);

    return 0;
}