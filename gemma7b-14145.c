//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: accurate
#include <stdio.h>
#include <string.h>

void beautify_html(char *html_code)
{
    char *p = html_code;
    char *q = NULL;
    int indent = 0;

    while (*p)
    {
        if (*p == '<')
        {
            q = strstr(p, ">");
            int tag_length = q - p + 1;

            if (indent > 0)
            {
                printf("\t");
                for (int i = 0; i < indent; i++)
                {
                    printf("\t");
                }
            }

            printf("<%s", p);

            for (int i = 0; i < tag_length - 1; i++)
            {
                printf("%c", p[i]);
            }

            printf(">\n");

            indent++;
        }
        else if (*p == '>')
        {
            indent--;
            printf("\n");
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
    char html_code[] = "<p>This is a sample HTML code.</p>"
                           "<div>This is a nested div.</div>"
                           "<span>This is a nested span.</span>";

    beautify_html(html_code);

    return 0;
}