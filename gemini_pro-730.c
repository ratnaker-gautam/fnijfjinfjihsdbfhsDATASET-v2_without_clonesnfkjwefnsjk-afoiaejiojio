//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// HTML tags that should be indented
static char *indent_tags[] = {
    "html", "head", "body", "div", "p", "h1", "h2", "h3", "h4", "h5", "h6",
    "ul", "ol", "li", "table", "tr", "td", "th", "form", "fieldset", "legend",
    "input", "textarea", "select", "option", "button", "label"
};
static int indent_tags_len = sizeof(indent_tags) / sizeof(char *);

// HTML tags that should be on their own line
static char *newline_tags[] = {
    "br", "hr", "img"
};
static int newline_tags_len = sizeof(newline_tags) / sizeof(char *);

// Function to indent a string
static char *indent_string(char *str, int level) {
    char *new_str = malloc(strlen(str) + level * 2 + 1);
    int i;

    for (i = 0; i < level * 2; i++) {
        new_str[i] = ' ';
    }
    strcpy(new_str + level * 2, str);

    return new_str;
}

// Function to beautify HTML code
char *beautify_html(char *html) {
    char *result = malloc(strlen(html) * 2 + 1);
    int i, j, level = 0;
    int in_tag = 0;
    char *tag_name = NULL;
    char *tag_content = NULL;

    for (i = 0; i < strlen(html); i++) {
        char c = html[i];

        if (c == '<') {
            in_tag = 1;
            if (tag_name != NULL) {
                free(tag_name);
            }
            tag_name = malloc(1);
            tag_name[0] = '\0';
        } else if (c == '>') {
            in_tag = 0;
            if (tag_content != NULL) {
                free(tag_content);
            }
            tag_content = malloc(1);
            tag_content[0] = '\0';

            // Check if the tag is an indent tag
            for (j = 0; j < indent_tags_len; j++) {
                if (strcmp(tag_name, indent_tags[j]) == 0) {
                    level++;
                    break;
                }
            }

            // Check if the tag is a newline tag
            for (j = 0; j < newline_tags_len; j++) {
                if (strcmp(tag_name, newline_tags[j]) == 0) {
                    strcat(result, "\n");
                    break;
                }
            }

            // Add the tag to the result
            strcat(result, indent_string(tag_name, level));
            strcat(result, tag_content);
            strcat(result, ">");
        } else {
            if (in_tag) {
                // Add the character to the tag name
                tag_name = realloc(tag_name, strlen(tag_name) + 2);
                tag_name[strlen(tag_name)] = c;
                tag_name[strlen(tag_name) + 1] = '\0';
            } else {
                // Add the character to the tag content
                tag_content = realloc(tag_content, strlen(tag_content) + 2);
                tag_content[strlen(tag_content)] = c;
                tag_content[strlen(tag_content) + 1] = '\0';
            }
        }
    }

    // Free the tag name and tag content
    free(tag_name);
    free(tag_content);

    return result;
}

// Main function
int main() {
    char *html = "<html>\n<head>\n<title>My Page</title>\n</head>\n<body>\n<h1>Hello World!</h1>\n<p>This is my page.</p>\n</body>\n</html>";
    char *beautified_html = beautify_html(html);

    printf("%s", beautified_html);

    free(beautified_html);

    return 0;
}