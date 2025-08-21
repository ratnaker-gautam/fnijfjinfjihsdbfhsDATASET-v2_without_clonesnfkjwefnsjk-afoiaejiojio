//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void beautify_html(char *html_code)
{
    int i, j, k, indent_level = 0, previous_level = -1;
    char buffer[MAX_BUFFER_SIZE], line[MAX_BUFFER_SIZE];

    // Convert HTML code to a line-oriented format
    strcpy(buffer, html_code);
    k = 0;
    for (i = 0; buffer[i] != '\0'; i++)
    {
        if (buffer[i] == '<' && buffer[i + 1] == ' ')
        {
            line[k++] = '\n';
            line[k++] = ' ';
        }
        line[k++] = buffer[i];
    }
    line[k] = '\0';

    // Indent lines based on nesting level
    for (i = 0; line[i] != '\0'; i++)
    {
        for (j = 0; line[j] != '\0'; j++)
        {
            if (line[j] == '}' && previous_level > indent_level)
            {
                indent_level--;
            }
            if (line[j] == '{' && previous_level < indent_level)
            {
                indent_level++;
            }
            if (indent_level > 0)
            {
                for (k = 0; k < indent_level; k++)
                {
                    line[j] = ' ';
                }
            }
        }
        previous_level = indent_level;
    }

    // Print the beautified HTML code
    printf("%s", line);
}

int main()
{
    char html_code[] = "<div><b>Hello, world!</b></div>\n";
    beautify_html(html_code);

    return 0;
}