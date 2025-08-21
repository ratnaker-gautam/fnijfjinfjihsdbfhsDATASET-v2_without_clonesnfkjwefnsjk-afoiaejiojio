//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024
#define INDENT "  "

void beautify_html(const char *html_input) {
    int indent_level = 0;
    int i = 0;
    char ch;

    while ((ch = html_input[i]) != '\0') {
        if (ch == '<') {
            // Check if it is a closing tag
            if (html_input[i + 1] == '/') {
                // Decrease indentation first
                indent_level--;
                // Print indentations
                for (int j = 0; j < indent_level; j++) {
                    printf("%s", INDENT);
                }
            }
            // Print the tag
            while (ch != '>' && ch != '\0') {
                putchar(ch);
                ch = html_input[++i];
            }
            putchar('>');
            // Increase indentation if it is an opening tag
            if (html_input[i - 1] != '/') {
                indent_level++;
            }
            printf("\n");
        } else {
            // Print text content
            while (ch != '<' && ch != '\0') {
                putchar(ch);
                ch = html_input[++i];
            }
            if (ch != '\0') {
                printf("\n");
            }
            continue; // Skip the iteration as we already handled the character
        }
        i++;
    }
}

char *remove_newlines(const char *html_input) {
    char *cleaned_html = (char *)malloc(strlen(html_input) + 1);
    int j = 0;

    for (int i = 0; html_input[i] != '\0'; i++) {
        if (html_input[i] != '\n') {
            cleaned_html[j++] = html_input[i];
        }
    }
    cleaned_html[j] = '\0';
    return cleaned_html;
}

int main() {
    char html_input[MAX_LENGTH];

    printf("Enter your HTML code (CTRL+D to end input):\n");
    // Reading multiple lines of input until EOF
    int length = 0;
    while (fgets(html_input + length, sizeof(html_input) - length, stdin)) {
        length += strlen(html_input + length);
        if (length >= MAX_LENGTH - 1) {
            fprintf(stderr, "Input too long!\n");
            return EXIT_FAILURE;
        }
    }

    // Remove newlines from the input
    char *cleaned_html = remove_newlines(html_input);
    
    printf("\nBeautified HTML:\n");
    beautify_html(cleaned_html);
    
    // Cleanup
    free(cleaned_html);
    return EXIT_SUCCESS;
}