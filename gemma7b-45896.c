//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define MAX_TOKENS 1024
#define MAX_NAME_LENGTH 256

typedef struct ResumeToken {
    char *name;
    char *value;
    struct ResumeToken *next;
} ResumeToken;

void parse_resume(char *resume_text) {
    char **tokens = NULL;
    char **name_tokens = NULL;
    ResumeToken *tokens_head = NULL;

    // Tokenize the resume text
    tokens = strtok(resume_text, ";");

    // Create a linked list of tokens
    for (int i = 0; tokens[i] != NULL; i++) {
        ResumeToken *new_token = malloc(sizeof(ResumeToken));
        new_token->name = strdup(tokens[i]);
        new_token->value = NULL;
        new_token->next = tokens_head;
        tokens_head = new_token;
    }

    // Extract name tokens
    name_tokens = strstr(tokens[0], "Name:");

    // Process name tokens
    for (int i = 0; name_tokens[i] != NULL; i++) {
        // Remove the "Name:" prefix
        name_tokens[i] = strchr(name_tokens[i], ":") + 1;

        // Add the name token to the linked list
        ResumeToken *new_token = malloc(sizeof(ResumeToken));
        new_token->name = strdup(name_tokens[i]);
        new_token->value = NULL;
        new_token->next = tokens_head;
        tokens_head = new_token;
    }

    // Free the memory allocated for tokens
    free(tokens);
    free(name_tokens);
}

int main() {
    char resume_text[] = "John Doe\n"
                           "123 Main St.\n"
                           "New York, NY 10001\n"
                           "(123) 456-7890\n"
                           "john.doe@example.com";

    parse_resume(resume_text);

    return 0;
}