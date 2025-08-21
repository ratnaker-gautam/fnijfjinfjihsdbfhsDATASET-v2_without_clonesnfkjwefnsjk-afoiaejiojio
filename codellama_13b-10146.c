//Code Llama-13B DATASET v1.0 Category: HTML beautifier ; Style: expert-level
// HTML beautifier program

#include <stdio.h>
#include <string.h>

#define MAX_LINE_LENGTH 100
#define MAX_HTML_TAG_LENGTH 10

// Structure to represent an HTML tag
typedef struct {
    char name[MAX_HTML_TAG_LENGTH];
    char value[MAX_LINE_LENGTH];
} html_tag_t;

// Function to parse an HTML tag from a line of text
html_tag_t parse_html_tag(char *line) {
    html_tag_t tag;
    char *tag_name_start = strchr(line, '<');
    char *tag_name_end = strchr(tag_name_start, '>');
    if (tag_name_start && tag_name_end) {
        int tag_name_length = tag_name_end - tag_name_start;
        strncpy(tag.name, tag_name_start + 1, tag_name_length - 1);
        tag.name[tag_name_length] = '\0';
        strcpy(tag.value, tag_name_end + 1);
        return tag;
    }
    return (html_tag_t){0};
}

// Function to beautify an HTML tag
char *beautify_html_tag(html_tag_t tag) {
    char *beautified_tag = malloc(MAX_LINE_LENGTH);
    sprintf(beautified_tag, "<%s>%s</%s>", tag.name, tag.value, tag.name);
    return beautified_tag;
}

// Function to beautify an HTML document
void beautify_html_document(char *html) {
    char *line = strtok(html, "\n");
    while (line != NULL) {
        html_tag_t tag = parse_html_tag(line);
        if (tag.name[0] != '\0') {
            char *beautified_tag = beautify_html_tag(tag);
            printf("%s\n", beautified_tag);
            free(beautified_tag);
        } else {
            printf("%s\n", line);
        }
        line = strtok(NULL, "\n");
    }
}

int main() {
    char html[] = "<html><body>Hello, world!</body></html>";
    beautify_html_document(html);
    return 0;
}