//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 64

typedef struct {
    char *value;
    int length;
} token_t;

token_t tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *value, int length) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens.\n");
        exit(1);
    }
    tokens[num_tokens].value = malloc(length + 1);
    strncpy(tokens[num_tokens].value, value, length);
    tokens[num_tokens].length = length;
    num_tokens++;
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *token;
    int token_length;
    int in_section = 0;
    int section_type = 0;
    int section_length = 0;

    if (argc!= 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            token_length = strlen(token);
            if (token_length > MAX_TOKEN_LENGTH) {
                printf("Error: Token too long.\n");
                exit(1);
            }
            add_token(token, token_length);
            token = strtok(NULL, " \t\r\n");
        }
    }

    fclose(file);

    printf("Name: %s\n", tokens[0].value);
    printf("Address: %s\n", tokens[1].value);
    printf("Phone: %s\n", tokens[2].value);
    printf("Email: %s\n", tokens[3].value);

    return 0;
}