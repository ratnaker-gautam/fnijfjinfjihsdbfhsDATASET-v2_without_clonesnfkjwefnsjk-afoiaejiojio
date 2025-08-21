//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: romantic
#include <stdio.h>
#include <string.h>

int main()
{
    char img[] = "$\"-.           /\n"
                     "\/\\_...__)\n"
                     "(\_/)   )\n"
                     " \___)  / \n"
                     "   \__) \n"
                     "     \___)\n"
                     "           / \n";

    int i, j;
    for (i = 0; img[i] != '\0'; i++)
    {
        for (j = 0; img[j] != '\0'; j++)
        {
            switch (img[j])
            {
                case '$':
                    printf("$");
                    break;
                case '-':
                    printf("-");
                    break;
                case '.':
                    printf(".");
                    break;
                case '/':
                    printf("/");
                    break;
                case '\\':
                    printf("\\");
                    break;
                case '_':
                    printf("_");
                    break;
                case ')':
                    printf(")");
                    break;
                case '(':
                    printf("(");
                    break;
                case ' ':
                    printf(" ");
                    break;
            }
        }
        printf("\n");
    }

    return 0;
}