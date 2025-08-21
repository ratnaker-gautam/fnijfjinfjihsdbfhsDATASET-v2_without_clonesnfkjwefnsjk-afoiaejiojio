//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

// Define a struct to represent a syntax element
typedef struct {
    char *name;    // name of the syntax element
    char *value;   // value of the syntax element
    struct syntax_element *next; // next syntax element in the list
} syntax_element;

// Define a function to parse a string and create a syntax tree
syntax_element *parse_string(const char *str) {
    syntax_element *root = NULL;
    char *ptr = str;

    // Iterate over the string and create a syntax tree
    while (*ptr != '\0') {
        // Check if the current character is a keyword
        if (strchr("if else switch case default", *ptr) != NULL) {
            // If it is a keyword, create a new syntax element and add it to the tree
            syntax_element *new_element = (syntax_element *)malloc(sizeof(syntax_element));
            new_element->name = (char *)malloc(strlen(ptr) + 1);
            strcpy(new_element->name, ptr);
            new_element->value = NULL;
            new_element->next = root;
            root = new_element;
        } else {
            // If it is not a keyword, check if it is a string
            if (*ptr == '"') {
                // If it is a string, create a new syntax element and add it to the tree
                syntax_element *new_element = (syntax_element *)malloc(sizeof(syntax_element));
                new_element->name = (char *)malloc(strlen(ptr) + 1);
                strcpy(new_element->name, ptr);
                new_element->value = NULL;
                new_element->next = root;
                root = new_element;
            }
        }
        ptr++;
    }
    return root;
}

// Define a function to print the syntax tree
void print_tree(syntax_element *root) {
    if (root == NULL) {
        return;
    }

    printf("Root: %s\n", root->name);

    // Recursively print the child elements
    print_tree(root->next);
}

int main() {
    // Define a string to parse
    const char *str = "if (x > 5) { print(\"x is greater than 5\"); } else if (x == 5) { print(\"x is equal to 5\"); } else { print(\"x is less than 5\"); }";

    // Parse the string and create a syntax tree
    syntax_element *root = parse_string(str);

    // Print the syntax tree
    print_tree(root);

    return 0;
}