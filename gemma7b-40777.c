//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: light-weight
#include <stdio.h>
#include <string.h>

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
                q = strstr(p, ">");
                if (q)
                {
                    int len = q - p;
                    char *nl = strchr(p, '\n');
                    if (nl)
                    {
                        int lines = (nl - p) / 2;
                        for (int i = 0; i < lines; i++)
                        {
                            for (int j = 0; j < indent; j++)
                            {
                                printf(" ");
                            }
                            printf(">\n");
                            indent++;
                        }
                    }
                }
                break;
            default:
                printf("%c", *p);
        }
        p++;
    }

    printf("\n");
}

int main()
{
    char html[] = "<p>This is a sample HTML code.</p>"
                     "<div>This is a nested div.</div>"
                     "<strong>Bold text</strong>";

    beautify_html(html);

    return 0;
}