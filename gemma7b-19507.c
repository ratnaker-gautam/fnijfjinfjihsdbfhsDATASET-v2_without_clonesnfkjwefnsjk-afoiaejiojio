//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: careful
#include <stdio.h>
#include <string.h>

void beautify_html(char *html)
{
    char *p = html;
    char *start = NULL;
    char *end = NULL;
    int indent = 0;

    while (*p)
    {
        if (start && end && (*p == '<' || *p == '>' || *p == '/'))
        {
            end = p;
            if (indent)
            {
                for (int i = 0; i < indent; i++)
                {
                    printf(" ");
                }
            }

            printf("%s", start);
            printf("%s", p);
            printf("\n");

            start = NULL;
            end = NULL;
            indent++;
        }
        else if (start == NULL && *p == ' ')
        {
            start = p;
        }
    }

    if (start)
    {
        for (int i = 0; i < indent; i++)
        {
            printf(" ");
        }

        printf("%s", start);
        printf("\n");
    }
}

int main()
{
    char html[] = "<p>This is a sample HTML code.</p>"
                   "<h1>This is a heading</h1>"
                   "<p>This is another paragraph of text.</p>";

    beautify_html(html);

    return 0;
}