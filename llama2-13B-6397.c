//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: portable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define a struct to represent a syntax element
typedef struct {
    char *name;    // name of the syntax element
    char *value;   // value of the syntax element
    struct syntax *next; // next syntax element in the list
} syntax;

// Define a function to parse a single syntax element
syntax *parse_syntax(char *str) {
    syntax *current = NULL;
    char *token = strtok(str, " ");

    while (token != NULL && token[0] != '\0') {
        // If the token is a name, allocate a new syntax element and set its name and value
        if (isalpha(token[0])) {
            current = (syntax *)malloc(sizeof(syntax));
            current->name = token;
            current->value = NULL;
            current->next = NULL;
            if ((token = strtok(NULL, " ")) != NULL) {
                // If the next token is a value, set the value of the current syntax element
                if (isdigit(token[0])) {
                    current->value = token;
                }
            }
        }
        // If the token is a space, move to the next token
        else if (token[0] == ' ') {
            token = strtok(NULL, " ");
        }
        // If the token is the end of the string, set the current syntax element as the last one
        else if (token[0] == '\0') {
            current->next = NULL;
        }
    }
    return current;
}

// Define a function to parse a syntax list
syntax *parse_syntax_list(char *str) {
    syntax *current = NULL;
    char *token = strtok(str, " ");

    while (token != NULL && token[0] != '\0') {
        current = parse_syntax(token);
        current->next = parse_syntax_list(token);
    }
    return current;
}

int main() {
    char *str = "a = 5; b = 10; c = a + b;";
    syntax *root = parse_syntax_list(str);

    // Print the syntax elements
    while (root != NULL) {
        printf("%s: %s\n", root->name, root->value);
        root = root->next;
    }

    return 0;
}