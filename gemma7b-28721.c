//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void beautify_html(char *html_code)
{
    char *p = html_code;
    int indent = 0;
    int state = 0;

    // Iterate over the HTML code
    while (*p)
    {
        // Open tags
        if (*p == '<')
        {
            state = 1;
            indent++;
        }

        // Close tags
        else if (*p == '>')
        {
            state = 0;
            indent--;
        }

        // Text
        else if (state == 0)
        {
            // Indent the text
            for (int i = 0; i < indent; i++)
            {
                printf(" ");
            }

            printf("%c", *p);
        }

        p++;
    }

    printf("\n");
}

int main()
{
    char html_code[] = "<p>This is a sample HTML code.</p>"
                         "<div>This is a div element.</div>"
                         "<p>This is another paragraph.</p>";

    beautify_html(html_code);

    return 0;
}