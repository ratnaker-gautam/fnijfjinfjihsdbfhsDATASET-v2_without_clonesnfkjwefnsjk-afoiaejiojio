//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: romantic
// A Knight's Tale in Morse Code

#include <stdio.h>
#include <string.h>

int main()
{
    char message[] = "My beloved, my shining knight, I have a tale to tell you in the language of clicks and dots.";
    int i, j, k, length = strlen(message);

    for (i = 0; i < length; i++)
    {
        switch (message[i])
        {
            case 'a':
                printf(".----");
                break;
            case 'b':
                printf("-....");
                break;
            case 'c':
                printf("-..");
                break;
            case 'd':
                printf(".");
                break;
            case 'e':
                printf("..");
                break;
            case 'f':
                printf("..-.");
                break;
            case 'g':
                printf("--.");
                break;
            case 'h':
                printf("....");
                break;
            case 'i':
                printf("..---");
                break;
            case 'j':
                printf(".---");
                break;
            case 'k':
                printf("-..");
                break;
            case 'l':
                printf(".-.");
                break;
            case 'm':
                printf("--");
                break;
            case 'n':
                printf("-.");
                break;
            case 'o':
                printf("---");
                break;
            case 'p':
                printf(".--.");
                break;
            case 'q':
                printf("--.-");
                break;
            case 'r':
                printf(".-");
                break;
            case 's':
                printf("...");
                break;
            case 't':
                printf("-");
                break;
            case 'u':
                printf("..-");
                break;
            case 'v':
                printf("...-");
                break;
            case 'w':
                printf(".--");
                break;
            case 'x':
                printf("-..--");
                break;
            case 'y':
                printf("--..");
                break;
            case 'z':
                printf("---..");
                break;
            case ' ':
                printf("/ ");
                break;
        }

        if (i < length - 1)
            printf(",");
    }

    printf("\n");

    return 0;
}