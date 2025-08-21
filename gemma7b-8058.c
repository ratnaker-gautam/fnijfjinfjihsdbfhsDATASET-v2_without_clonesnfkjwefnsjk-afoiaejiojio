//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: genius
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

void beautify_html(char *html_code)
{
    char *p = html_code;
    char buffer[MAX_BUFFER_SIZE];
    int i = 0;
    int indent = 0;

    while (*p)
    {
        switch (*p)
        {
            case '<':
                indent++;
                break;
            case ' ':
                if (indent)
                {
                    for (int j = 0; j < indent; j++)
                    {
                        buffer[i++] = ' ';
                    }
                }
                break;
            case '>':
                indent--;
                break;
            default:
                buffer[i++] = *p;
                break;
        }
        p++;
    }

    buffer[i] = '\0';
    printf("%s", buffer);
}

int main()
{
    char html_code[] = "<p><b>Hello, world!</b></p>";

    beautify_html(html_code);

    return 0;
}