//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char text[100];
    int i, j, length, height;

    printf("Enter text: ");
    fgets(text, 100, stdin);

    length = strlen(text);
    height = length / 10 + 1;

    printf("ASCII art:\n");

    for (i = 0; i < height; i++)
    {
        for (j = 0; j < length; j++)
        {
            if (text[j] != '\0')
            {
                switch (text[j])
                {
                    case 'a':
                        printf(" ");
                        break;
                    case 'b':
                        printf("||");
                        break;
                    case 'c':
                        printf("()()()");
                        break;
                    case 'd':
                        printf("^^");
                        break;
                    case 'e':
                        printf("_____");
                        break;
                    default:
                        printf(" ");
                        break;
                }
            }
            else
            {
                printf(" ");
            }
        }

        printf("\n");
    }

    return 0;
}