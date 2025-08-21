//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 100

typedef struct token {
    char *text;
    int length;
    int type;
} token_t;

enum {
    TOKEN_WORD,
    TOKEN_NUMBER,
    TOKEN_DATE,
    TOKEN_EMAIL,
    TOKEN_PHONE,
    TOKEN_ADDRESS,
    TOKEN_URL,
    TOKEN_COMPANY,
    TOKEN_SKILL,
    TOKEN_CERTIFICATION,
    TOKEN_EDUCATION,
    TOKEN_PROJECT,
    TOKEN_LANGUAGE,
    TOKEN_REFERENCE,
    TOKEN_SUMMARY,
    TOKEN_OBJECTIVE,
    TOKEN_EXPERIENCE,
    TOKEN_OTHER
};

typedef struct {
    int num_tokens;
    token_t tokens[MAX_TOKENS];
} resume_t;

void add_token(resume_t *resume, char *text, int length, int type) {
    if (resume->num_tokens >= MAX_TOKENS) {
        printf("Error: Maximum number of tokens reached.\n");
        exit(1);
    }
    token_t *token = &resume->tokens[resume->num_tokens];
    token->text = malloc(length + 1);
    strncpy(token->text, text, length);
    token->text[length] = '\0';
    token->length = length;
    token->type = type;
    resume->num_tokens++;
}

void print_tokens(resume_t *resume) {
    for (int i = 0; i < resume->num_tokens; i++) {
        printf("%s (%d)\n", resume->tokens[i].text, resume->tokens[i].type);
    }
}

int main() {
    char input[MAX_TOKEN_LENGTH];
    resume_t resume;
    resume.num_tokens = 0;

    printf("Enter your resume:\n");
    fgets(input, MAX_TOKEN_LENGTH, stdin);

    char *token = strtok(input, " \n\r\t,.?!;:");
    while (token!= NULL) {
        int length = strlen(token);
        if (length > MAX_TOKEN_LENGTH) {
            printf("Error: Token is too long.\n");
            exit(1);
        }
        add_token(&resume, token, length, TOKEN_WORD);
        token = strtok(NULL, " \n\r\t,.?!;:");
    }

    print_tokens(&resume);

    return 0;
}