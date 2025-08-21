//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: standalone
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void beautify_html(char *html_code)
{
    char *p = html_code;
    char *start = NULL;
    char *end = NULL;
    int nesting_level = 0;

    while (*p)
    {
        if (*p == '<')
        {
            start = p;
            end = strstr(p, ">");

            if (start && end)
            {
                int tag_length = end - start - 1;
                int spaces = nesting_level * 2;

                for (int i = 0; i < spaces; i++)
                {
                    printf(" ");
                }

                printf("%s\n", start);
            }

            nesting_level++;
        }
        else if (*p == '>')
        {
            nesting_level--;
        }

        p++;
    }
}

int main()
{
    char html_code[] = "<p>This is a sample HTML code.</p>"
                            "<div>This is a nested div.</div>"
                            "<p>This is another paragraph.</p>";

    beautify_html(html_code);

    return 0;
}