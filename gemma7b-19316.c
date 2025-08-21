//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void beautify_html(char *html_code)
{
    char *p = html_code;
    char *q = NULL;
    int nesting_depth = 0;

    while (*p)
    {
        if (*p == '<')
        {
            q = strstr(p, ">");
            int tag_length = q - p;
            int spaces_to_add = nesting_depth * 2;

            for (int i = 0; i < spaces_to_add; i++)
            {
                printf(" ");
            }

            printf("<%s>", p);

            if (tag_length > 1)
            {
                printf("%.*s", tag_length - 1, "");
            }

            printf(">\n");

            nesting_depth++;
        }
        else if (*p == '>')
        {
            nesting_depth--;
        }
        else
        {
            printf("%c", *p);
        }
    }

    printf("\n");
}

int main()
{
    char html_code[] = "<div><b>Hello, world!</b></div>";

    beautify_html(html_code);

    return 0;
}