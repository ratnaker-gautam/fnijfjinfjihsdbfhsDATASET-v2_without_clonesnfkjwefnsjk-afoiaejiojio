//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void beautify_html(char *html)
{
    int i, j, k, indent = 0;
    char line[1024], temp[1024];

    for (i = 0; html[i] != '\0'; i++)
    {
        switch (html[i])
        {
            case '<':
                indent = 0;
                break;
            case ' ':
                if (indent > 0)
                {
                    for (j = 0; j < indent; j++)
                    {
                        fprintf(stdout, " ");
                    }
                }
                fprintf(stdout, "%c", html[i]);
                break;
            default:
                fprintf(stdout, "%c", html[i]);
                if (html[i + 1] == '>' && indent == 0)
                {
                    fprintf(stdout, "\n");
                    indent++;
                }
                break;
        }
    }

    return;
}

int main()
{
    char html[] = "<p>This is a sample HTML code.</p>\n"
                   "<div>This is a div element.</div>\n"
                   "<h3>This is a heading.</h3>\n"
                   "<p>This is another paragraph.</p>\n";

    beautify_html(html);

    return 0;
}