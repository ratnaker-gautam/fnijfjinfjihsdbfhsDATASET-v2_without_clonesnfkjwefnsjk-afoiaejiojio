//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

void beautify_html(char *html)
{
    int i, j, k, l, indent = 0, flag = 0;
    char *p, *q, *r, line[1024], tmp[1024];

    printf("Beautified HTML:\n\n");

    for (i = 0; html[i] != '\0'; i++)
    {
        p = html;
        q = strchr(p, '<');
        r = strchr(p, '>');

        if (q && r)
        {
            l = r - q;
            sprintf(line, "  %.*s", l, q);
            printf("%s\n", line);
            indent++;
        }
        else
        {
            printf("%c", html[i]);
            if (flag)
            {
                printf("\n");
                flag = 0;
            }
        }

        if (html[i] == '\n')
        {
            flag = 1;
            indent--;
        }
    }

    printf("\n");
}

int main()
{
    char html[] = "<p>This is a sample HTML code.</p>\n"
                   "<h1>Hello, world!</h1>\n"
                   "<ul>\n"
                   "<li>This is a list item.</li>\n"
                   "<li>Another list item.</li>\n"
                   "</ul>\n";

    beautify_html(html);

    return 0;
}