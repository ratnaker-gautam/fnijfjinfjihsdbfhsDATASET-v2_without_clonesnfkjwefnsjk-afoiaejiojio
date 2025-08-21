//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char **MorseCodeTable = {".-", "-...", "-.-", ".-", "....", "..", "--.", "--", "....-"};

int main()
{
    char text[] = "HELLO WORLD";
    char *pText = text;
    int i = 0;

    printf("Original Text: %s\n", text);

    while (*pText)
    {
        switch (*pText)
        {
            case 'a':
            case 'A':
                printf("%s ", MorseCodeTable[0]);
                break;
            case 'b':
            case 'B':
                printf("%s ", MorseCodeTable[1]);
                break;
            case 'c':
            case 'C':
                printf("%s ", MorseCodeTable[2]);
                break;
            case 'd':
            case 'D':
                printf("%s ", MorseCodeTable[3]);
                break;
            case 'e':
            case 'E':
                printf("%s ", MorseCodeTable[4]);
                break;
            case 'f':
            case 'F':
                printf("%s ", MorseCodeTable[5]);
                break;
            case 'g':
            case 'G':
                printf("%s ", MorseCodeTable[6]);
                break;
            case 'h':
            case 'H':
                printf("%s ", MorseCodeTable[7]);
                break;
            case 'i':
            case 'I':
                printf("%s ", MorseCodeTable[8]);
                break;
            case 'j':
            case 'J':
                printf("%s ", MorseCodeTable[9]);
                break;
            case 'k':
            case 'K':
                printf("%s ", MorseCodeTable[10]);
                break;
            case 'l':
            case 'L':
                printf("%s ", MorseCodeTable[11]);
                break;
            case 'm':
            case 'M':
                printf("%s ", MorseCodeTable[12]);
                break;
            case 'n':
            case 'N':
                printf("%s ", MorseCodeTable[13]);
                break;
            case 'o':
            case 'O':
                printf("%s ", MorseCodeTable[14]);
                break;
            case 'p':
            case 'P':
                printf("%s ", MorseCodeTable[15]);
                break;
            case 'q':
            case 'Q':
                printf("%s ", MorseCodeTable[16]);
                break;
            case 'r':
            case 'R':
                printf("%s ", MorseCodeTable[17]);
                break;
            case 's':
            case 'S':
                printf("%s ", MorseCodeTable[18]);
                break;
            case 't':
            case 'T':
                printf("%s ", MorseCodeTable[19]);
                break;
            case 'u':
            case 'U':
                printf("%s ", MorseCodeTable[20]);
                break;
            case 'v':
            case 'V':
                printf("%s ", MorseCodeTable[21]);
                break;
            case 'w':
            case 'W':
                printf("%s ", MorseCodeTable[22]);
                break;
            case 'x':
            case 'X':
                printf("%s ", MorseCodeTable[23]);
                break;
            case 'y':
            case 'Y':
                printf("%s ", MorseCodeTable[24]);
                break;
            case 'z':
            case 'Z':
                printf("%s ", MorseCodeTable[25]);
                break;
            case ' ':
                printf("..--- ");
                break;
            default:
                printf("Unknown character: %c", *pText);
                break;
        }

        pText++;
    }

    printf("\n");

    return 0;
}