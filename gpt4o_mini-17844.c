//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TAG_LENGTH 100
#define MAX_HTML_LENGTH 1024

void parseHtml(const char *html, int *position);
void displayTag(const char *tag, int depth);

void parseTag(const char *html, int *position, char *tag) {
    int i = 0;
    while (html[*position] != '>' && html[*position] != '\0' && i < MAX_TAG_LENGTH - 1) {
        if (html[*position] == '<' && html[*position + 1] == '/') {
            return; // End of tag
        }
        tag[i++] = html[*position];
        (*position)++;
    }
    tag[i] = '\0'; // Null-terminate the tag
    if (html[*position] == '>') {
        (*position)++; // Move past '>'
    }
}

void parseHtml(const char *html, int *position) {
    char tag[MAX_TAG_LENGTH];
    int depth = 0;

    while (html[*position] != '\0') {
        if (html[*position] == '<') {
            // Check for closing tag
            if (html[*position + 1] == '/') {
                (*position)++;
                while (html[*position] != '>' && html[*position] != '\0') {
                    (*position)++;
                }
                if (html[*position] == '>') {
                    (*position)++;
                }
                depth--;
            } else {
                // It's an opening tag
                (*position)++;
                parseTag(html, position, tag);
                displayTag(tag, depth);
                depth++;
            }
        } else {
            (*position)++;
        }
    }
}

void displayTag(const char *tag, int depth) {
    for (int i = 0; i < depth; ++i) {
        printf("  "); // Indent based on depth
    }
    printf("<%s>\n", tag);
}

int main() {
    char *htmlDocument = "<html><body><h1>Title</h1><p>Paragraph with <a href='#'>link</a>.</p></body></html>";
    int position = 0;

    printf("Parsing HTML Document:\n");
    parseHtml(htmlDocument, &position);

    return 0;
}