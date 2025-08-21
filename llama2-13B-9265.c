//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to print a newline character
void print_newline() {
    printf("\n");
}

// Function to print an indentation level
void print_indentation(int level) {
    for (int i = 0; i < level; i++) {
        printf("    ");
    }
}

// Function to print an HTML element
void print_element(const char* name, const char* content) {
    printf("<%s", name);
    if (content != NULL) {
        printf(">%s</%s", content, name);
    } else {
        printf("/>");
    }
}

// Function to print an HTML attribute
void print_attribute(const char* name, const char* value) {
    printf(" %s='%s'", name, value);
}

// Function to print an HTML tag
void print_tag(const char* name, const char* content, int level) {
    print_indentation(level);
    print_element(name, content);
    print_newline();
}

// Function to print an HTML document
void print_document(const char* title, const char* content) {
    print_newline();
    print_tag("!DOCTYPE", NULL, 1);
    print_tag("html", NULL, 2);
    print_tag("head", NULL, 3);
    print_attribute("title", title);
    print_newline();
    print_tag("body", content, 4);
    print_newline();
    print_tag("html", NULL, 2);
}

int main() {
    char title[] = "My HTML Beautifier";
    char content[] = "This is some sample content.";

    print_document(title, content);

    return 0;
}