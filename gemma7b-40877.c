//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

void beautify(char **str)
{
    int i, j, k, l, n, nl, indent = 0;
    char ch, prevch = '\0';

    n = strlen(*str);
    nl = 0;
    for (i = 0; i < n; i++)
    {
        ch = (*str)[i];
        if (ch == '{' || ch == '[')
        {
            indent++;
            prevch = ch;
        }
        else if (ch == '}' || ch == ']')
        {
            indent--;
            prevch = '\0';
        }
        else if (prevch == '{' || prevch == '[')
        {
            for (j = l; j < i; j++)
            {
                printf(" ");
            }
            printf("%c", ch);
            l = i;
        }
        else
        {
            printf("%c", ch);
        }
    }

    printf("\n");
}

int main()
{
    char *str = "This is a string with braces and brackets.\n"
                   "{This is a nested block.} [This is another nested block.]\n"
                   "The brackets and braces are used to group blocks of code.";

    beautify(&str);

    return 0;
}