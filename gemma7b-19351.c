//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {
    char buffer[MAX_BUFFER_SIZE];
    char *p = buffer;

    printf("Enter C syntax code: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Parse the C syntax code
    while (*p) {
        // Identifier
        if (*p >= 'a' && *p <= 'z') {
            printf("Identifier: %c\n", *p);
            p++;
        }

        // Keyword
        else if (*p >= 'A' && *p <= 'Z') {
            printf("Keyword: %c\n", *p);
            p++;
        }

        // Operator
        else if (*p == '+' || *p == '-' || *p == '*' || *p == '/') {
            printf("Operator: %c\n", *p);
            p++;
        }

        // Parentheses
        else if (*p == '(' || *p == ')') {
            printf("Parentheses: %c\n", *p);
            p++;
        }

        // Comments
        else if (*p == '/' && *(p + 1) == '/') {
            printf("Comment: %s\n", p + 1);
            p += 2;
        }

        // Other characters
        else {
            printf("Other character: %c\n", *p);
            p++;
        }
    }

    return 0;
}