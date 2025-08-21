//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: lively
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void beautify_html(char **html, int *len)
{
    int i, j, k, l, ind = 0, found = 0;
    char tmp[MAX];

    for (i = 0; html && i < *len; i++)
    {
        l = 0;
        for (j = i; html && html[j] && html[j] != '<'; j++)
        {
            tmp[l++] = html[j];
        }

        tmp[l] = '\0';

        if (found)
        {
            printf("  ");
        }

        printf("<span style=\"font-weight: bold\">%s</span>\n", tmp);

        found = 1;

        for (k = 0; tmp[k] && tmp[k] != '<'; k++)
        {
            html[i] = tmp[k];
            i++;
        }

        ind++;
    }

    *len = i;
}

int main()
{
    char html[] = "<p>This is a sample HTML string with <b>bold text</b> and <i>italic text</i>.</p>";
    int len = strlen(html);

    beautify_html(&html, &len);

    printf("%s", html);

    return 0;
}