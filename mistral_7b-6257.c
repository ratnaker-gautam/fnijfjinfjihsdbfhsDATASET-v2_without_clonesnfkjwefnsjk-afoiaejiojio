//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: single-threaded
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1000

void process_line(char *line) {
    int i, j;
    char *token;

    // Remove leading whitespace
    for (i = 0; i < strlen(line) && isspace((unsigned char)line[i]); i++);
    if (i >= strlen(line)) return;

    // Tokenize the line
    token = strtok(line, " ,\t\n");
    while (token != NULL) {
        // Convert each token to lowercase
        for (i = 0; token[i] != '\0'; i++) {
            token[i] = tolower((unsigned char)token[i]);
        }

        // Check if the token starts with 'if' or 'else'
        if (strlen(token) >= 2 && (token[0] == 'i' && token[1] == 'f')) {
            // Found an if or else statement, process it
            if (!strcmp(token, "if")) {
                token = strtok(NULL, ":");
                if (token == NULL) {
                    fprintf(stderr, "Error: Missing ':' in if statement\n");
                    return;
                }

                // Process the condition
                process_condition(token);

                token = strtok(NULL, "{");
                if (token == NULL) {
                    fprintf(stderr, "Error: Missing '{' in if statement\n");
                    return;
                }

                // Process the statements inside the if block
                process_statements(strtok(NULL, "}"));
            } else if (!strcmp(token, "else")) {
                token = strtok(NULL, ":");
                if (token == NULL) {
                    fprintf(stderr, "Error: Missing ':' in else statement\n");
                    return;
                }

                // Process the statements inside the else block
                process_statements(strtok(NULL, "}"));
            }
        }

        token = strtok(NULL, " ,\t\n");
    }
}

void process_condition(char *condition) {
    // TODO: Implement condition processing
}

void process_statements(char *statements) {
    // TODO: Implement statement processing
}

int main() {
    char line[MAX_LINE_LEN];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        process_line(line);
    }

    return 0;
}