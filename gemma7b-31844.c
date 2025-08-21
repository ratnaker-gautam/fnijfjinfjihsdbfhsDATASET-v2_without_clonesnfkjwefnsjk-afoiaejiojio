//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

void beautify_html(char *html_code)
{
    int i = 0;
    int state = 0;
    char prev_char = '\0';

    while (html_code[i] != '\0')
    {
        switch (state)
        {
            case 0:
                if (html_code[i] == '<')
                {
                    state = 1;
                    prev_char = html_code[i];
                }
                else
                {
                    printf("%c", html_code[i]);
                }
                break;
            case 1:
                if (html_code[i] == '>' && prev_char == '<')
                {
                    state = 0;
                    printf("\n");
                }
                else
                {
                    printf("%c", html_code[i]);
                }
                break;
            default:
                printf("%c", html_code[i]);
                break;
        }

        i++;
    }

    printf("\n");
}

int main()
{
    char html_code[] = "<p>This is a sample HTML code.</p><b>Bold text</b>";
    beautify_html(html_code);

    return 0;
}