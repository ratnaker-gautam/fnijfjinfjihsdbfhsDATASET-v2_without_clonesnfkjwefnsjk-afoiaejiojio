//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

void generate_ascii_art(char *str)
{
    int i, j, len = strlen(str);
    for (i = 0; i < len; i++)
    {
        switch (str[i])
        {
            case 'a':
            case 'A':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 218);
                }
                break;
            case 'b':
            case 'B':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 219);
                }
                break;
            case 'c':
            case 'C':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 220);
                }
                break;
            case 'd':
            case 'D':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 221);
                }
                break;
            case 'e':
            case 'E':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 222);
                }
                break;
            case 'f':
            case 'F':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 223);
                }
                break;
            case 'g':
            case 'G':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 224);
                }
                break;
            case 'h':
            case 'H':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 225);
                }
                break;
            case 'i':
            case 'I':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 226);
                }
                break;
            case 'j':
            case 'J':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 227);
                }
                break;
            case 'k':
            case 'K':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 228);
                }
                break;
            case 'l':
            case 'L':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 229);
                }
                break;
            case 'm':
            case 'M':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 230);
                }
                break;
            case 'n':
            case 'N':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 231);
                }
                break;
            case 'o':
            case 'O':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 232);
                }
                break;
            case 'p':
            case 'P':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 233);
                }
                break;
            case 'q':
            case 'Q':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 234);
                }
                break;
            case 'r':
            case 'R':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 235);
                }
                break;
            case 's':
            case 'S':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 236);
                }
                break;
            case 't':
            case 'T':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 237);
                }
                break;
            case 'u':
            case 'U':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 238);
                }
                break;
            case 'v':
            case 'V':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 239);
                }
                break;
            case 'w':
            case 'W':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 240);
                }
                break;
            case 'x':
            case 'X':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 241);
                }
                break;
            case 'y':
            case 'Y':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 242);
                }
                break;
            case 'z':
            case 'Z':
                for (j = 0; j < MAX; j++)
                {
                    printf("%c", 243);
                }
                break;
            default:
                printf("%c", 32);
        }
    }
    printf("\n");
}

int main()
{
    char str[] = "Romeo and Juliet";
    generate_ascii_art(str);
    return 0;
}