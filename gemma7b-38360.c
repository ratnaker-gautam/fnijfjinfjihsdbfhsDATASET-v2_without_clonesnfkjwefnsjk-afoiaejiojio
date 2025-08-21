//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    char text[200];
    printf("Enter text: ");
    fgets(text, 200, stdin);

    int i, len = 0;
    for (i = 0; text[i] != '\0'; i++)
    {
        len++;
    }

    int height = len / 10 + 1;
    int width = len * 2 + 1;

    char **ascii_art = (char**)malloc(height * sizeof(char*));
    for (i = 0; i < height; i++)
    {
        ascii_art[i] = (char*)malloc(width * sizeof(char));
    }

    for (i = 0; text[i] != '\0'; i++)
    {
        switch (text[i])
        {
            case 'a': case 'A': ascii_art[0][i] = 97; break;
            case 'b': case 'B': ascii_art[0][i] = 98; break;
            case 'c': case 'C': ascii_art[0][i] = 99; break;
            case 'd': case 'D': ascii_art[0][i] = 100; break;
            case 'e': case 'E': ascii_art[0][i] = 101; break;
            case 'f': case 'F': ascii_art[0][i] = 102; break;
            case 'g': case 'G': ascii_art[0][i] = 103; break;
            case 'h': case 'H': ascii_art[0][i] = 104; break;
            case 'i': case 'I': ascii_art[0][i] = 105; break;
            case 'j': case 'J': ascii_art[0][i] = 106; break;
            case 'k': case 'K': ascii_art[0][i] = 107; break;
            case 'l': case 'L': ascii_art[0][i] = 108; break;
            case 'm': case 'M': ascii_art[0][i] = 109; break;
            case 'n': case 'N': ascii_art[0][i] = 110; break;
            case 'o': case 'O': ascii_art[0][i] = 111; break;
            case 'p': case 'P': ascii_art[0][i] = 112; break;
            case 'q': case 'Q': ascii_art[0][i] = 113; break;
            case 'r': case 'R': ascii_art[0][i] = 114; break;
            case 's': case 'S': ascii_art[0][i] = 115; break;
            case 't': case 'T': ascii_art[0][i] = 116; break;
            case 'u': case 'U': ascii_art[0][i] = 117; break;
            case 'v': case 'V': ascii_art[0][i] = 118; break;
            case 'w': case 'W': ascii_art[0][i] = 119; break;
            case 'x': case 'X': ascii_art[0][i] = 120; break;
            case 'y': case 'Y': ascii_art[0][i] = 121; break;
            case 'z': case 'Z': ascii_art[0][i] = 122; break;
            default: ascii_art[0][i] = 32; break;
        }
    }

    for (i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            printf("%c ", ascii_art[i][j]);
        }
        printf("\n");
    }

    free(ascii_art);

    return 0;
}