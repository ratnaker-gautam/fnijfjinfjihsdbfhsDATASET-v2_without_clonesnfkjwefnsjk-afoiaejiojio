//Code Llama-13B DATASET v1.0 Category: HTML beautifier ; Style: retro
#include <stdio.h>
#include <string.h>

#define BUFFER_SIZE 1024

void beautify_html(char *html) {
    char buffer[BUFFER_SIZE];
    int i, j;

    // Remove all tabs and spaces
    for (i = 0, j = 0; html[i]; i++) {
        if (html[i] != ' ' && html[i] != '\t') {
            buffer[j++] = html[i];
        }
    }
    buffer[j] = '\0';

    // Remove all multiple spaces and tabs
    for (i = 0, j = 0; buffer[i]; i++) {
        if (buffer[i] != ' ' && buffer[i] != '\t') {
            buffer[j++] = buffer[i];
        }
        if (buffer[i] == ' ' || buffer[i] == '\t') {
            while (buffer[i] == ' ' || buffer[i] == '\t') {
                i++;
            }
            i--;
        }
    }
    buffer[j] = '\0';

    // Add newlines and indentation
    for (i = 0, j = 0; buffer[i]; i++) {
        if (buffer[i] == '<') {
            buffer[j++] = buffer[i];
            buffer[j++] = '\n';
            while (buffer[i] != '>' && buffer[i]) {
                buffer[j++] = buffer[i++];
            }
            buffer[j++] = '\n';
        } else {
            buffer[j++] = buffer[i];
        }
    }
    buffer[j] = '\0';

    printf("%s\n", buffer);
}

int main() {
    char html[] = "<html><body><h1>Hello, world!</h1></body></html>";
    beautify_html(html);
    return 0;
}