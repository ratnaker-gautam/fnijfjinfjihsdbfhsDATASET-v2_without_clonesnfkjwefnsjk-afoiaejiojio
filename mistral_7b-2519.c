//MISTRAL-7B DATASET v1.0 Category: URL Sanitizer ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 1024
#define MAX_STACK_SIZE 128

typedef enum { QUERY_STRING, PATH, PROTOCOL } url_parts;

typedef struct stack_node_s {
    char c;
    url_parts part;
} stack_node;

stack_node stack[MAX_STACK_SIZE];
int top = -1;

void push(char c, url_parts part) {
    if (top >= MAX_STACK_SIZE) {
        fprintf(stderr, "Stack overflow\n");
        exit(1);
    }
    top++;
    stack[top] = (stack_node){c, part};
}

url_parts pop() {
    if (top < 0) {
        fprintf(stderr, "Stack underflow\n");
        exit(1);
    }
    return stack[top--].part;
}

void consume_whitespace() {
    while (isspace(getchar())) {}
}

void handle_query_string(char *str) {
    char *end = strchr(str, '&');
    if (end != NULL) {
        *end = '\0';
        while (*str != '=' && *str != '\0') {
            consume_whitespace();
            if (*str == '\0') {
                fprintf(stderr, "Missing '=' in query string\n");
                exit(1);
            }
            push(*str++, QUERY_STRING);
        }
        if (*str == '=') {
            str++;
        }
        handle_query_string(str);
    }
}

void sanitize_url(char *url) {
    int i = 0;
    consume_whitespace();

    if (*url == 'http://' || *url == 'https://') {
        push(*url++, PROTOCOL);
        url_parts part = pop();
        while (*url && part != PATH) {
            part = pop();
            if (part != PROTOCOL) {
                fprintf(stderr, "Invalid URL format\n");
                exit(1);
            }
            push(*url++, PROTOCOL);
        }
    } else {
        fprintf(stderr, "URL must start with 'http://' or 'https://'\n");
        exit(1);
    }

    if (*url == '/') {
        push(*url++, PATH);
        url_parts part = pop();
        while (*url) {
            part = pop();
            if (part != PATH && part != QUERY_STRING) {
                if (*url != '?' && (*url != '/' || top > 0 && stack[top].part == PATH)) {
                    if (!isalnum(*url) && !isdigit(*url) && strchr("./?#", *url) == NULL) {
                        fprintf(stderr, "Invalid character in URL: %c\n", *url);
                        exit(1);
                    }
                }
                push(*url++, PATH);
            }
        }

        if (*url == '?') {
            push(*url++, QUERY_STRING);
            handle_query_string(url);
        }
    } else {
        fprintf(stderr, "URL must start with a valid path\n");
        exit(1);
    }

    // Print sanitized URL
    printf("Sanitized URL: ");
    while (top >= 0) {
        printf("%c", stack[top--].c);
    }
    printf("\n");
}

int main() {
    char url[MAX_URL_LENGTH];
    printf("Enter a URL: ");
    fgets(url, MAX_URL_LENGTH, stdin);

    url[strcspn(url, "\n")] = '\0';
    sanitize_url(url);

    return 0;
}