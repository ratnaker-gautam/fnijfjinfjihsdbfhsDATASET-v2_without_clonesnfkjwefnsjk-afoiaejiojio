//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void beautify_html(char *html_code)
{
    char *p = html_code;
    char *q = NULL;
    int indent = 0;

    while (*p)
    {
        switch (*p)
        {
            case '<':
                q = strstr(p, ">");
                if (q)
                {
                    int tag_length = q - p;
                    int spaces = 2 * indent + 1;
                    char *new_p = realloc(html_code, MAX_BUFFER_SIZE);
                    memcpy(new_p, html_code, p - html_code);
                    new_p[p - html_code] = '\n';
                    new_p[p - html_code + 1] = ' ';
                    new_p[p - html_code + 2] = '\n';
                    indent++;
                    html_code = new_p;
                }
                break;
            case '>':
                indent--;
                break;
            default:
                break;
        }

        p++;
    }

    return;
}

int main()
{
    char *html_code = "<b>Hello, world!</b>";

    beautify_html(html_code);

    printf("%s", html_code);

    return 0;
}