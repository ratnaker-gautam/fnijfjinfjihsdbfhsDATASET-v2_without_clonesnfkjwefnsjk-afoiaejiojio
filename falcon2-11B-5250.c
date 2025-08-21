//Falcon2-11B DATASET v1.0 Category: HTML beautifier ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

void html_beautify(char* html) {
    int i, j;
    char ch;
    char *line;
    int n, line_length, indent;

    n = strlen(html);
    line = (char *) malloc(n * sizeof(char));
    line_length = 0;
    indent = 0;

    for (i = 0; i < n; i++) {
        ch = html[i];

        if (ch == '\n') {
            if (indent > 0) {
                line_length += sprintf(line + line_length, "  ");
                line_length += 4;
                indent--;
            } else {
                line_length += sprintf(line + line_length, "\n");
                line_length += 2;
            }
            line_length = 0;
            indent = 0;
        } else if (ch == '<') {
            line_length += sprintf(line + line_length, "<");
            line_length += 1;
            indent++;
        } else if (ch == '>') {
            line_length += sprintf(line + line_length, ">");
            line_length += 1;
            indent--;
        } else if (ch == '&') {
            line_length += sprintf(line + line_length, "&amp;");
            line_length += 6;
        } else if (ch == '\"') {
            line_length += sprintf(line + line_length, "&quot;");
            line_length += 6;
        } else if (ch == '\'') {
            line_length += sprintf(line + line_length, "&apos;");
            line_length += 7;
        } else {
            line_length += sprintf(line + line_length, "%c", ch);
            line_length += 1;
        }
    }

    free(line);
    printf("%s", html);
}

int main() {
    char html[] = "<!DOCTYPE html><html><head><title>Romeo and Juliet</title></head><body><h1>Romeo and Juliet</h1><p>Romeo and Juliet is a tragedy written by William Shakespeare early in his career about two young star-crossed lovers whose deaths ultimately reconcile their feuding families.</p></body></html>";
    html_beautify(html);
    return 0;
}