//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void beautify_html(char *html_code)
{
    char *p, *q, *r, **lines, **formatted_lines;

    // Allocate memory for lines and formatted lines
    lines = malloc(1000);
    formatted_lines = malloc(1000);

    // Split the HTML code into lines
    p = html_code;
    q = lines;
    while (p)
    {
        r = strchr(p, '\n');
        if (r)
        {
            *q++ = p;
            *q = '\0';
        }
        else
        {
            *q++ = p;
            *q = '\0';
            p = NULL;
        }
    }

    // Format each line
    for (p = lines; *p; p++)
    {
        // Indent the first line
        if (!strcmp(p, lines))
        {
            sprintf(formatted_lines, "<p>\n\t%s", p);
        }
        // Indent the remaining lines
        else
        {
            sprintf(formatted_lines, "\t%s", p);
        }
    }

    // Join the formatted lines
    r = formatted_lines;
    while (*r)
    {
        printf("%s", r);
    }

    // Free memory
    free(lines);
    free(formatted_lines);
}

int main()
{
    char html_code[] = "<p>This is a sample HTML code.<br><b>This is bold text.</b><p>This is the second paragraph.</p>";

    beautify_html(html_code);

    return 0;
}