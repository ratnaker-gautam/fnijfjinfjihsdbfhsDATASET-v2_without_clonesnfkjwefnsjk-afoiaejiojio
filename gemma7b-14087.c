//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void beautify_html(char *html_code)
{
    char *p = html_code;
    char *start = NULL;
    char *end = NULL;

    while (*p)
    {
        if (start == NULL && strstr(p, "<") != NULL)
        {
            start = p;
            end = NULL;
        }

        if (start && strstr(p, ">") != NULL)
        {
            end = p;
            if (end - start > 0)
            {
                int lines = count_lines(start, end);
                indent(start, lines);
            }
            start = NULL;
        }
        p++;
    }

    free(html_code);
}

int count_lines(char *start, char *end)
{
    int lines = 0;
    char *p = start;

    while (p <= end)
    {
        if (*p == '\n')
        {
            lines++;
        }
        p++;
    }

    return lines;
}

void indent(char *start, int lines)
{
    char *p = start;

    for (int i = 0; i < lines; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            *p++ = ' ';
        }
    }
}

int main()
{
    char *html_code = "<!DOCTYPE html>\n<html>\n<head>\n  <title>My Page</title>\n</head>\n<body>\n  <h1>Hello, world!</h1>\n  <p>This is a paragraph of text.</p>\n</body>\n</html>";

    beautify_html(html_code);

    printf("%s", html_code);

    return 0;
}