//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char text[100];
    printf("Enter text: ");
    fgets(text, 100, stdin);

    int text_length = strlen(text);
    int i;

    // Allocate memory for ASCII art
    char *ascii_art = (char *)malloc((text_length + 1) * 4);

    // Generate ASCII art
    for (i = 0; i < text_length; i++)
    {
        switch (text[i])
        {
            case 'a':
            case 'A':
                ascii_art[i] = 'O';
                break;
            case 'b':
            case 'B':
                ascii_art[i] = 'o';
                break;
            case 'c':
            case 'C':
                ascii_art[i] = '@';
                break;
            case 'd':
            case 'D':
                ascii_art[i] = 'D';
                break;
            case 'e':
            case 'E':
                ascii_art[i] = 'E';
                break;
            case 'f':
            case 'F':
                ascii_art[i] = 'F';
                break;
            case 'g':
            case 'G':
                ascii_art[i] = 'G';
                break;
            case 'h':
            case 'H':
                ascii_art[i] = 'H';
                break;
            case 'i':
            case 'I':
                ascii_art[i] = 'I';
                break;
            case 'j':
            case 'J':
                ascii_art[i] = 'J';
                break;
            case 'k':
            case 'K':
                ascii_art[i] = 'K';
                break;
            case 'l':
            case 'L':
                ascii_art[i] = 'L';
                break;
            case 'm':
            case 'M':
                ascii_art[i] = 'M';
                break;
            case 'n':
            case 'N':
                ascii_art[i] = 'N';
                break;
            case 'o':
            case 'O':
                ascii_art[i] = 'O';
                break;
            case 'p':
            case 'P':
                ascii_art[i] = 'P';
                break;
            case 'q':
            case 'Q':
                ascii_art[i] = 'Q';
                break;
            case 'r':
            case 'R':
                ascii_art[i] = 'R';
                break;
            case 's':
            case 'S':
                ascii_art[i] = 'S';
                break;
            case 't':
            case 'T':
                ascii_art[i] = 'T';
                break;
            case 'u':
            case 'U':
                ascii_art[i] = 'U';
                break;
            case 'v':
            case 'V':
                ascii_art[i] = 'V';
                break;
            case 'w':
            case 'W':
                ascii_art[i] = 'W';
                break;
            case 'x':
            case 'X':
                ascii_art[i] = 'X';
                break;
            case 'y':
            case 'Y':
                ascii_art[i] = 'Y';
                break;
            case 'z':
            case 'Z':
                ascii_art[i] = 'Z';
                break;
            default:
                ascii_art[i] = '.';
        }
    }

    // Print ASCII art
    printf("ASCII Art:\n");
    printf("%s\n", ascii_art);

    // Free memory
    free(ascii_art);

    return 0;
}