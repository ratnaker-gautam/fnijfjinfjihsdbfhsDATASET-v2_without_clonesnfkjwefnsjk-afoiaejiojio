//Code Llama-13B DATASET v1.0 Category: HTML beautifier ; Style: romantic
/*
 * C HTML Beautifier
 *
 * Written in a romantic style
 *
 */

#include <stdio.h>
#include <string.h>

#define INDENT_SIZE 4

void beautify_html(char *html) {
    int i, j, k, n;
    char *buffer, *tag, *content;

    buffer = malloc(strlen(html) + 1);
    if (!buffer) {
        printf("Error: Could not allocate memory for buffer\n");
        return;
    }

    for (i = 0, j = 0, k = 0, n = 0; html[i] != '\0'; i++) {
        if (html[i] == '<') {
            tag = html + i;
            while (html[i] != '>') i++;
            content = html + i + 1;
            while (html[i] != '<') i++;

            memcpy(buffer + j, tag, i - k);
            j += i - k;

            memcpy(buffer + j, content, i - k);
            j += i - k;

            k = i + 1;
        } else if (html[i] == '>') {
            tag = html + i;
            while (html[i] != '<') i++;
            content = html + i + 1;
            while (html[i] != '>') i++;

            memcpy(buffer + j, tag, i - k);
            j += i - k;

            memcpy(buffer + j, content, i - k);
            j += i - k;

            k = i + 1;
        }
    }

    memcpy(buffer + j, html + k, strlen(html + k) + 1);

    printf("%s\n", buffer);
    free(buffer);
}

int main(void) {
    char html[] = "<html>\n<head>\n<title>Hello World</title>\n</head>\n<body>\n<h1>Hello World</h1>\n</body>\n</html>";
    beautify_html(html);
    return 0;
}