//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

void beautify_html(char *html_code)
{
    int i = 0;
    int line_number = 1;
    char previous_char = '\0';

    while (html_code[i] != '\0')
    {
        if (html_code[i] == '<')
        {
            line_number++;
            previous_char = html_code[i];
        }
        else if (previous_char == '<' && html_code[i] == '>' && html_code[i - 1] != '/')
        {
            int indent_level = 0;
            char *tag_name = "";

            for (int j = i; html_code[j] != '>'; j++)
            {
                if (html_code[j] == '/')
                {
                    tag_name = &html_code[j - 1];
                    break;
                }
                indent_level++;
            }

            printf("%*s", indent_level * 2, "");
            printf("<%s>\n", tag_name);
        }
        else
        {
            printf("%c", html_code[i]);
        }

        i++;
    }

    return;
}

int main()
{
    char *html_code = "<div><b>Hello, world!</b></div>\n";

    beautify_html(html_code);

    return 0;
}