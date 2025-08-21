//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024

// Function prototypes
void beautify_html(const char *html, char *beautified);
void indent_str(char *str, int indent_level);
void print_love_message();

int main() {
    print_love_message();
    
    char html[MAX_LENGTH];
    char beautified[MAX_LENGTH * 2] = {};

    printf("My Dearest, please enter your HTML code (end with a single 'exit' line):\n");

    // Read input until 'exit' line is encountered
    size_t len = 0;
    while (1) {
        if (fgets(html, sizeof(html), stdin) == NULL) {
            break;
        }
        if (strcmp(html, "exit\n") == 0) {
            break;
        }
        strncat(beautified, html, sizeof(beautified) - strlen(beautified) - 1);
        len += strlen(html);
    }

    // Beautify the HTML code entered by the user
    char beautified_html[MAX_LENGTH * 2] = {};
    beautify_html(beautified, beautified_html);

    printf("\nYour beautified HTML is:\n\n");
    printf("%s\n", beautified_html);
    
    return 0;
}

void beautify_html(const char *html, char *beautified) {
    int indent_level = 0;
    char *p = (char *)html;
    char *q = beautified;
    
    while (*p) {
        if (*p == '<' && *(p + 1) != '/') {
            // New tag, increase indent after writing it
            indent_str(q, indent_level);
            while (*p && *p != '>') {
                *q++ = *p++;
            }
            *q++ = *p++; // Add '>'
            indent_level++;
        } else if (*p == '<' && *(p + 1) == '/') {
            // Closing tag, decrease indent before writing it
            indent_level--;
            indent_str(q, indent_level);
            while (*p && *p != '>') {
                *q++ = *p++;
            }
            *q++ = *p++; // Add '>'
        } else if (*p == '\n') {
            // Ignore new lines directly to keep structure
            p++;
            continue;
        } else {
            // Write normal characters
            *q++ = *p++;
        }
        
        if (*(p - 1) == '>') {
            *q++ = '\n'; // New line after each tag for clarity
        }
    }
    *q = '\0'; // Null-terminate beautified string
}

void indent_str(char *str, int indent_level) {
    for (int i = 0; i < indent_level; i++) {
        *str++ = '\t'; // Use tab character for indent
    }
}
  
void print_love_message() {
    printf("=== A Romantic HTML Beautifier ===\n");
    printf("In the realm of love and lines of code,\n");
    printf("Where every tag embraces its own abode.\n");
    printf("Let us beautify your HTML with care,\n");
    printf("Like a tender kiss, a sweet affair.\n\n");
}