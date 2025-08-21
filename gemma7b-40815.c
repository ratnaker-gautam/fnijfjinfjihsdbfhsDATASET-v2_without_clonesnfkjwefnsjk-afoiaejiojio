//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1024

void text_to_ascii_art(char *text)
{
    int text_length = strlen(text);
    int i, j;

    for (i = 0; i < text_length; i++)
    {
        switch (text[i])
        {
            case 'a':
            case 'A':
                for (j = 0; j < 5; j++)
                {
                    printf("*\n");
                }
                break;
            case 'b':
            case 'B':
                for (j = 0; j < 3; j++)
                {
                    printf("*\n");
                }
                break;
            case 'c':
            case 'C':
                printf("***\n");
                break;
            case 'd':
            case 'D':
                printf("*****\n");
                break;
            case 'e':
            case 'E':
                for (j = 0; j < 7; j++)
                {
                    printf("*\n");
                }
                break;
            default:
                printf("?\n");
        }
    }

    printf("\n");
}

int main()
{
    char text[MAX_TEXT_LENGTH];

    printf("Enter text: ");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    text_to_ascii_art(text);

    return 0;
}