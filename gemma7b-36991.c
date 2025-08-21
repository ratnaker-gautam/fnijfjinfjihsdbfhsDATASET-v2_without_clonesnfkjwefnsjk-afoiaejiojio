//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: happy
// A dancing frog in a pond.
#include <stdio.h>

int main()
{
    char text[] = "The quick brown fox jumps over the lazy dog.";
    int i = 0;

    printf("Original text: %s\n", text);

    for (i = 0; text[i] != '\0'; i++)
    {
        switch (text[i])
        {
            case 'a':
            case 'e':
            case 'i':
            case 'o':
            case 'u':
                printf(".---");
                break;
            case 'b':
            case 'f':
            case 'h':
            case 'k':
            case 'n':
            case 'r':
            case 't':
                printf("-....");
                break;
            case 'c':
            case 'g':
            case 'j':
            case 'p':
            case 's':
            case 'x':
            case 'z':
                printf("--..");
                break;
            case 'A':
            case 'E':
            case 'I':
            case 'O':
            case 'U':
                printf(".-.-.-");
                break;
            case 'B':
            case 'F':
            case 'H':
            case 'K':
            case 'N':
            case 'R':
            case 'T':
                printf("-..---");
                break;
            case 'C':
            case 'G':
            case 'J':
            case 'P':
            case 'S':
            case 'X':
            case 'Z':
                printf("--.-.");
                break;
            default:
                printf("...");
                break;
        }

        if (text[i + 1] != '\0')
        {
            printf("/ ");
        }
    }

    printf("\n");

    return 0;
}