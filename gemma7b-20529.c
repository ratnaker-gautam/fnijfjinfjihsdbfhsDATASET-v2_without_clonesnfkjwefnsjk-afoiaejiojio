//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

int main() {
    char buffer[MAX_BUFFER_SIZE] = "";
    char *ptr = buffer;
    int state = 0;

    printf("Enter C Syntax: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Lexical Analysis
    while (*ptr) {
        switch (state) {
            case 0:
                if (*ptr >= 'a' && *ptr <= 'z') {
                    state = 1;
                    printf("Identifier: ");
                    ptr++;
                } else if (*ptr >= 'A' && *ptr <= 'Z') {
                    state = 1;
                    printf("Identifier: ");
                    ptr++;
                } else if (*ptr == ' ') {
                    state = 2;
                } else {
                    printf("Syntax Error: Unexpected character.\n");
                    return 1;
                }
                break;
            case 1:
                if (*ptr >= 'a' && *ptr <= 'z') {
                    ptr++;
                } else if (*ptr == '_') {
                    ptr++;
                } else if (*ptr == ')') {
                    state = 0;
                    printf("Keyword: ");
                } else {
                    printf("Syntax Error: Unexpected character.\n");
                    return 1;
                }
                break;
            case 2:
                if (*ptr == ';') {
                    state = 0;
                    printf("Statement End.\n");
                } else if (*ptr == '{' ) {
                    state = 3;
                } else {
                    printf("Syntax Error: Unexpected character.\n");
                    return 1;
                }
                break;
            case 3:
                if (*ptr == '}') {
                    state = 0;
                    printf("Block End.\n");
                } else {
                    printf("Syntax Error: Unexpected character.\n");
                    return 1;
                }
                break;
            default:
                printf("Syntax Error: Invalid state.\n");
                return 1;
        }
    }

    return 0;
}