//Gemma-7B DATASET v1.0 Category: Alien Language Translator ; Style: shape shifting
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100

char alien_language[MAX_WORDS][20];
int alien_language_size = 0;

void translate_alien(char *alien_word)
{
    int i = 0;
    for (i = 0; alien_word[i] != '\0'; i++)
    {
        switch (alien_word[i])
        {
            case 'a':
                alien_language[alien_language_size][i] = 'A';
                break;
            case 'b':
                alien_language[alien_language_size][i] = 'B';
                break;
            case 'c':
                alien_language[alien_language_size][i] = 'C';
                break;
            case 'd':
                alien_language[alien_language_size][i] = 'D';
                break;
            case 'e':
                alien_language[alien_language_size][i] = 'E';
                break;
            case 'f':
                alien_language[alien_language_size][i] = 'F';
                break;
            case 'g':
                alien_language[alien_language_size][i] = 'G';
                break;
            case 'h':
                alien_language[alien_language_size][i] = 'H';
                break;
            case 'i':
                alien_language[alien_language_size][i] = 'I';
                break;
            case 'j':
                alien_language[alien_language_size][i] = 'J';
                break;
            case 'k':
                alien_language[alien_language_size][i] = 'K';
                break;
            case 'l':
                alien_language[alien_language_size][i] = 'L';
                break;
            case 'm':
                alien_language[alien_language_size][i] = 'M';
                break;
            case 'n':
                alien_language[alien_language_size][i] = 'N';
                break;
            case 'o':
                alien_language[alien_language_size][i] = 'O';
                break;
            case 'p':
                alien_language[alien_language_size][i] = 'P';
                break;
            case 'q':
                alien_language[alien_language_size][i] = 'Q';
                break;
            case 'r':
                alien_language[alien_language_size][i] = 'R';
                break;
            case 's':
                alien_language[alien_language_size][i] = 'S';
                break;
            case 't':
                alien_language[alien_language_size][i] = 'T';
                break;
            case 'u':
                alien_language[alien_language_size][i] = 'U';
                break;
            case 'v':
                alien_language[alien_language_size][i] = 'V';
                break;
            case 'w':
                alien_language[alien_language_size][i] = 'W';
                break;
            case 'x':
                alien_language[alien_language_size][i] = 'X';
                break;
            case 'y':
                alien_language[alien_language_size][i] = 'Y';
                break;
            case 'z':
                alien_language[alien_language_size][i] = 'Z';
                break;
        }
    }
    alien_language_size++;
}

int main()
{
    char alien_word[20] = "xyz abc";

    translate_alien(alien_word);

    printf("%s", alien_language[0]);

    return 0;
}