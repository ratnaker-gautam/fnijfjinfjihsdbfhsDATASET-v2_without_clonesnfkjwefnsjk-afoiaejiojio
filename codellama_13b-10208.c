//Code Llama-13B DATASET v1.0 Category: HTML beautifier ; Style: distributed
// Distributed HTML Beautifier
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to beautify HTML
void beautify_html(char *html) {
    // Split HTML into individual lines
    char *lines[100];
    int line_count = 0;
    char *p = strtok(html, "\n");
    while (p != NULL) {
        lines[line_count] = p;
        line_count++;
        p = strtok(NULL, "\n");
    }

    // Remove leading and trailing whitespace from each line
    for (int i = 0; i < line_count; i++) {
        char *line = lines[i];
        int start = 0;
        while (line[start] == ' ') start++;
        int end = strlen(line) - 1;
        while (line[end] == ' ') end--;
        line[end + 1] = '\0';
        memmove(line, line + start, end - start + 1);
    }

    // Reassemble HTML
    char *beautified_html = malloc(strlen(html));
    int index = 0;
    for (int i = 0; i < line_count; i++) {
        char *line = lines[i];
        strcpy(beautified_html + index, line);
        index += strlen(line);
        if (i < line_count - 1) {
            beautified_html[index] = '\n';
            index++;
        }
    }

    // Print beautified HTML
    printf("%s\n", beautified_html);
}

// Main function
int main() {
    // HTML to beautify
    char html[] = "<html>\n<head>\n<title>Beautify Me</title>\n</head>\n<body>\n<h1>Beautify Me</h1>\n<p>This is a paragraph.</p>\n</body>\n</html>";

    // Call beautify function
    beautify_html(html);

    return 0;
}