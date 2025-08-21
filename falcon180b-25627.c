//Falcon-180B DATASET v1.0 Category: HTML beautifier ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_SIZE 2048

// Function to remove leading/trailing white spaces from a string
void trim(char* str) {
    int start = 0;
    int end = strlen(str) - 1;

    while (isspace(str[start])) {
        start++;
    }

    while (isspace(str[end])) {
        end--;
    }

    str[end + 1] = '\0';
    memmove(str, str + start, end + 1 - start);
}

// Function to check if a string is a valid HTML tag
bool is_html_tag(char* str) {
    int i = 0;

    while (str[i]!= '\0') {
        if (!isalnum(str[i])) {
            return false;
        }
        i++;
    }

    return true;
}

// Function to format HTML code
void format_html(char* html, int indent_size) {
    char* line = strtok(html, "\n");
    int line_num = 0;
    int indent_level = 0;

    while (line!= NULL) {
        line_num++;

        // Check if line contains a valid HTML tag
        if (is_html_tag(line)) {
            indent_level = 0;
        } else {
            indent_level = indent_size;
        }

        // Add indentation spaces to the line
        for (int i = 0; i < indent_level; i++) {
            strcat(line, " ");
        }

        // Remove leading/trailing white spaces from the line
        trim(line);

        // Print the formatted line
        printf("%d: %s\n", line_num, line);

        line = strtok(NULL, "\n");
    }
}

int main() {
    char* html_code = "<!DOCTYPE html>\n"
                       "<html>\n"
                       " <head>\n"
                       "  <title>Example HTML Page</title>\n"
                       " </head>\n"
                       " <body>\n"
                       "  <h1>Welcome to my HTML page!</h1>\n"
                       "  <p>This is an example of HTML formatting.</p>\n"
                       " </body>\n"
                       "</html>";

    printf("Original HTML code:\n");
    printf("%s", html_code);

    printf("\n\nFormatted HTML code:\n");
    format_html(html_code, 4);

    return 0;
}