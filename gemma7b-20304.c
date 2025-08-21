//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER 1024

void beautify_html(char *);

int main()
{
    char buffer[MAX_BUFFER];

    printf("Enter HTML code: ");
    fgets(buffer, MAX_BUFFER, stdin);

    beautify_html(buffer);

    printf("Beautified HTML:\n");
    printf("%s", buffer);

    return 0;
}

void beautify_html(char *html)
{
    char *p = html;
    char *q = NULL;
    int indent = 0;

    while (*p)
    {
        switch (*p)
        {
            case '<':
                q = strchr(p, '>');
                if (q)
                {
                    int num_spaces = q - p;
                    for (int i = 0; i < num_spaces; i++)
                    {
                        printf(" ");
                    }
                    printf("%c", *p);
                    indent++;
                }
                else
                {
                    printf("%c", *p);
                }
                break;
            case '>':
                printf("%c", *p);
                indent--;
                break;
            default:
                if (indent)
                {
                    for (int i = 0; i < indent; i++)
                    {
                        printf(" ");
                    }
                }
                printf("%c", *p);
                break;
        }

        p++;
    }

    printf("\n");
}