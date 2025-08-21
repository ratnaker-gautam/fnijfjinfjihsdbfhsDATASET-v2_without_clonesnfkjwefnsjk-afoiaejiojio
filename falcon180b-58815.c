//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 64

typedef struct {
    char *value;
    int count;
} token_t;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        token_t tokens[MAX_TOKENS];
        int num_tokens = 0;
        char *token = strtok(line, " \t\r\n");
        while (token!= NULL && num_tokens < MAX_TOKENS) {
            int token_len = strlen(token);
            if (token_len > MAX_TOKEN_LENGTH) {
                printf("Token too long: %s\n", token);
                continue;
            }
            token_t *t = &tokens[num_tokens++];
            t->value = strdup(token);
            t->count = 1;
        }
        for (int i = 0; i < num_tokens; i++) {
            token_t *t = &tokens[i];
            for (int j = i + 1; j < num_tokens; j++) {
                if (strcmp(t->value, tokens[j].value) == 0) {
                    t->count += tokens[j].count;
                    tokens[j].count = 0;
                }
            }
        }
        for (int i = 0; i < num_tokens; i++) {
            if (tokens[i].count > 0) {
                printf("%s: %d\n", tokens[i].value, tokens[i].count);
            }
        }
    }

    fclose(fp);
    return 0;
}