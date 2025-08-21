//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void beautify_html(char *html_code)
{
    char *p = html_code;
    char *q = NULL;
    int indent = 0;

    // Allocate memory for the beautified HTML code
    html_code = (char *)realloc(html_code, strlen(html_code) * 2);

    // Iterate over the HTML code
    for (p = html_code; *p != '\0'; p++)
    {
        // Check if the current character is a tag or an opening brace
        if (*p == '<' || *p == '{' || *p == '[')
        {
            // Indent the current line
            for (int i = 0; i < indent; i++)
            {
                q = strcat(html_code, " ");
            }

            // Write the tag or opening brace
            q = strcat(html_code, p);

            // Increment the indent for the next line
            indent++;
        }
        // Check if the current character is a closing brace
        else if (*p == '>' || *p == '}' || *p == ']')
        {
            // Decrement the indent for the next line
            indent--;
        }
    }

    // Return the beautified HTML code
    return html_code;
}

int main()
{
    char *html_code = "<p>This is a <b>bold</b> sentence.</p>";

    beautify_html(html_code);

    printf("%s", html_code);

    return 0;
}