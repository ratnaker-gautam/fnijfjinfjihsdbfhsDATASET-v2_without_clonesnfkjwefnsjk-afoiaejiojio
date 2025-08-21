//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>

void beautify_html(char *);

int main()
{
    char html_code[] = "<p>This is a simple HTML paragraph.</p>"
                           "<p>It contains some <b>bold text</b> and <i>italic text</i>.</p>"
                           "<p>The text is <u>underlined</u> and <u><strong>strong</strong></u>.</p>";

    beautify_html(html_code);

    printf("%s", html_code);

    return 0;
}

void beautify_html(char *html_code)
{
    // Add line breaks after each closing tag
    char *p = html_code;
    while (*p)
    {
        if (*p == '>' && p[-1] != ' ')
        {
            *p++ = '\n';
        }
        else
        {
            p++;
        }
    }

    // Indent block elements
    p = html_code;
    while (*p)
    {
        if (*p == '<' && p[1] == 'b' && p[2] == '>' && p[3] == ' ' && p[4] == '>'
           || *p == '<' && p[1] == 'i' && p[2] == '>' && p[3] == ' ' && p[4] == '>'
           || *p == '<' && p[1] == 'u' && p[2] == '>' && p[3] == ' ' && p[4] == '>'
           || *p == '<' && p[1] == 'strong' && p[2] == '>'
           )
        {
            int i = 0;
            for (; i < 5; i++)
            {
                p++;
            }
            *p++ = '\t';
        }
        else
        {
            p++;
        }
    }
}