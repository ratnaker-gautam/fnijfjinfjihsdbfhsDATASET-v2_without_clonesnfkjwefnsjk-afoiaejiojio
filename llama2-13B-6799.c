//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_LEN 1024
#define SAFE_STRlen(str) (str ? strlen(str) : 0)

int main(void) {
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    // Create a secure environment
    char *env = getenv("SECURE_ENV");
    if (env == NULL) {
        env = "NO_SECURE_ENV";
    }
    if (strcmp(env, "NO_SECURE_ENV") == 0) {
        // Secure mode disabled, allow any input
        return 0;
    }

    // Read input from standard input
    while ((read = getline(&line, &len, stdin) != -1)) {
        // Parse the input line
        if (strchr(line, '(') != NULL) {
            // Parse parentheses balanced expression
            char *start = line;
            char *end = strchr(start, ')');
            if (end == NULL) {
                // No closing ')' found, reject input
                printf("Invalid input: %s\n", line);
                continue;
            }
            char *expr = malloc(end - start + 1);
            strcpy(expr, start);
            parse_expr(expr);
            free(expr);
        } else {
            // Parse a simple expression
            char *expr = line;
            parse_expr(expr);
        }
    }

    return 0;
}

void parse_expr(char *expr) {
    // Parse the expression
    char *token = strtok(expr, " ");
    while (token != NULL) {
        // Check for invalid tokens
        if (strchr(token, '(') != NULL || strchr(token, ')') != NULL) {
            printf("Invalid token %s\n", token);
            return;
        }
        // Evaluate the token
        int val = eval(token);
        // Print the result
        printf("%d\n", val);
        token = strtok(NULL, " ");
    }
}

int eval(char *token) {
    // Evaluate the token
    if (strcmp(token, "0") == 0) {
        return 0;
    } else if (strcmp(token, "1") == 0) {
        return 1;
    } else if (strcmp(token, "2") == 0) {
        return 2;
    } else if (strcmp(token, "3") == 0) {
        return 3;
    } else {
        // Unknown token, reject input
        printf("Invalid token %s\n", token);
        return -1;
    }
}