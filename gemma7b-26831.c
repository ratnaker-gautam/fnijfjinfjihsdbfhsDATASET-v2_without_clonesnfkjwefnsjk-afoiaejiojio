//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char text[200];
    int i, j, k;
    system("clear");

    printf("Enter a text: ");
    fgets(text, 200, stdin);

    printf("Enter the font size (default is 3): ");
    int size = 3;
    scanf("%d", &size);

    printf("Enter the number of rows (default is 10): ");
    int rows = 10;
    scanf("%d", &rows);

    system("cls");

    for(i = 0; i < rows; i++)
    {
        for(j = 0; j < size; j++)
        {
            for(k = 0; k < strlen(text); k++)
            {
                switch(text[k])
                {
                    case 'a':
                    case 'A':
                        printf("%c", 248);
                        break;
                    case 'b':
                    case 'B':
                        printf("%c", 246);
                        break;
                    case 'c':
                    case 'C':
                        printf("%c", 244);
                        break;
                    case 'd':
                    case 'D':
                        printf("%c", 242);
                        break;
                    case 'e':
                    case 'E':
                        printf("%c", 240);
                        break;
                    case 'f':
                    case 'F':
                        printf("%c", 238);
                        break;
                    case 'g':
                    case 'G':
                        printf("%c", 236);
                        break;
                    case 'h':
                    case 'H':
                        printf("%c", 234);
                        break;
                    case 'i':
                    case 'I':
                        printf("%c", 232);
                        break;
                    case 'j':
                    case 'J':
                        printf("%c", 230);
                        break;
                    case 'k':
                    case 'K':
                        printf("%c", 228);
                        break;
                    case 'l':
                    case 'L':
                        printf("%c", 226);
                        break;
                    case 'm':
                    case 'M':
                        printf("%c", 224);
                        break;
                    case 'n':
                    case 'N':
                        printf("%c", 222);
                        break;
                    case 'o':
                    case 'O':
                        printf("%c", 220);
                        break;
                    case 'p':
                    case 'P':
                        printf("%c", 218);
                        break;
                    case 'q':
                    case 'Q':
                        printf("%c", 216);
                        break;
                    case 'r':
                    case 'R':
                        printf("%c", 214);
                        break;
                    case 's':
                    case 'S':
                        printf("%c", 212);
                        break;
                    case 't':
                    case 'T':
                        printf("%c", 210);
                        break;
                    case 'u':
                    case 'U':
                        printf("%c", 208);
                        break;
                    case 'v':
                    case 'V':
                        printf("%c", 206);
                        break;
                    case 'w':
                    case 'W':
                        printf("%c", 204);
                        break;
                    case 'x':
                    case 'X':
                        printf("%c", 202);
                        break;
                    case 'y':
                    case 'Y':
                        printf("%c", 200);
                        break;
                    case 'z':
                    case 'Z':
                        printf("%c", 198);
                        break;
                    default:
                        printf("%c", 32);
                }
            }
            printf("\n");
        }
    }

    return 0;
}