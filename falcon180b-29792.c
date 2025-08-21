//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100

typedef struct {
    char *name;
    char *value;
} token_t;

token_t tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *name, char *value) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Maximum number of tokens reached.\n");
        return;
    }
    tokens[num_tokens].name = strdup(name);
    tokens[num_tokens].value = strdup(value);
    num_tokens++;
}

void print_tokens() {
    int i;
    for (i = 0; i < num_tokens; i++) {
        printf("%s: %s\n", tokens[i].name, tokens[i].value);
    }
}

int main() {
    FILE *fp;
    char line[1024];
    char *token;
    char *name;
    char *value;
    int in_section = 0;
    int section_level = 0;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            if (in_section) {
                if (strcmp(token, "[") == 0) {
                    section_level++;
                } else if (strcmp(token, "]") == 0) {
                    section_level--;
                    if (section_level == 0) {
                        in_section = 0;
                    }
                } else if (strcmp(token, "=") == 0) {
                    name = strdup(token);
                    token = strtok(NULL, " \t\r\n");
                    if (token!= NULL) {
                        value = strdup(token);
                        add_token(name, value);
                    }
                }
            } else if (strcmp(token, "[") == 0) {
                in_section = 1;
                section_level = 1;
            }
        }
    }

    fclose(fp);
    print_tokens();

    return 0;
}