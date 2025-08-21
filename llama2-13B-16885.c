//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TAB_SIZE 4
#define SPACE_SIZE 2

// Function to remove extra whitespaces and tabs
void clean_whitespace(char *str) {
    char *ptr = str;
    while (*ptr != '\0') {
        if (*ptr == ' ' || *ptr == '\t') {
            while (*ptr == ' ' || *ptr == '\t') {
                ptr++;
            }
        } else {
            break;
        }
    }
    *ptr = '\0';
}

// Function to convert tabs to spaces
void tabs_to_spaces(char *str) {
    char *ptr = str;
    while (*ptr != '\0') {
        if (*ptr == '\t') {
            ptr += TAB_SIZE - 1;
            while (*ptr == ' ' && ptr < str + strlen(str)) {
                *ptr++ = ' ';
            }
        } else {
            *ptr++ = *ptr;
        }
    }
}

// Function to convert spaces to tabs
void spaces_to_tabs(char *str) {
    char *ptr = str;
    while (*ptr != '\0') {
        if (*ptr == ' ') {
            ptr += SPACE_SIZE - 1;
            while (*ptr == '\t' && ptr < str + strlen(str)) {
                *ptr++ = '\t';
            }
        } else {
            *ptr++ = *ptr;
        }
    }
}

// Function to beautify HTML code
void html_beautify(char *input) {
    // Clean whitespaces and tabs
    clean_whitespace(input);

    // Convert tabs to spaces
    tabs_to_spaces(input);

    // Convert spaces to tabs
    spaces_to_tabs(input);

    // Remove empty tags
    char *ptr = input;
    while (*ptr != '\0') {
        if (*ptr == '<' && ptr[1] == '/') {
            // Check if the tag is empty
            if (ptr[2] == '\0') {
                // Remove the empty tag
                ptr = strchr(ptr, '<') + 1;
                *ptr = '\0';
            }
        }
        ptr++;
    }
}

int main() {
    char input[] = "<html><body><p>This is a paragraph of text.</p><ul><li>This is an unordered list item.</li></ul></body></html>";
    char output[100];

    html_beautify(input);
    strcpy(output, input);

    printf("%s\n", output);

    return 0;
}