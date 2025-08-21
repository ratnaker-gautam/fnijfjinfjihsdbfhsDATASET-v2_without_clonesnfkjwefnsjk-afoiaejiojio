//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_LENGTH 1024

// Define a struct to represent a syntax element
struct syntax_element {
    char *name;    // name of the syntax element
    char *value;   // value of the syntax element
    struct syntax_element *next;  // next element in the list
};

// Define a function to parse a syntax element
struct syntax_element *parse_syntax_element(char *str) {
    struct syntax_element *se = malloc(sizeof(struct syntax_element));
    char *name = strtok(str, " ");
    char *value = strtok(NULL, " ");
    se->name = name;
    se->value = value;
    se->next = NULL;
    return se;
}

// Define a function to parse a list of syntax elements
struct syntax_element *parse_syntax_list(char *str) {
    struct syntax_element *head = NULL;
    char *token;
    while ((token = strtok(str, " ")) != NULL) {
        head = parse_syntax_element(token);
        if (head != NULL) {
            head->next = parse_syntax_list(token);
        }
    }
    return head;
}

int main() {
    char str[] = "if (x > 5) { y = 10; } else { z = 20; }";
    struct syntax_element *se = parse_syntax_list(str);
    assert(se != NULL);
    assert(strcmp(se->name, "if") == 0);
    assert(strcmp(se->value, "x > 5") == 0);
    se = se->next;
    assert(se != NULL);
    assert(strcmp(se->name, "y") == 0);
    assert(strcmp(se->value, "10") == 0);
    se = se->next;
    assert(se != NULL);
    assert(strcmp(se->name, "else") == 0);
    assert(strcmp(se->value, " ") == 0);
    se = se->next;
    assert(se != NULL);
    assert(strcmp(se->name, "z") == 0);
    assert(strcmp(se->value, "20") == 0);
    return 0;
}