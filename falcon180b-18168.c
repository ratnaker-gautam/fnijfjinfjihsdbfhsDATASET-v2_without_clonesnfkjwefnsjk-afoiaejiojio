//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: curious
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 100
#define MIN_TOKEN_LEN 3

typedef struct {
    char *token;
    int is_spam;
} Token;

int is_spam(char *word) {
    if (strstr(word, "viagra") || strstr(word, "cialis")) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char input_line[1000];
    char token[MAX_TOKEN_LEN];
    int num_tokens = 0;
    Token tokens[MAX_TOKENS];
    int i;

    while (fgets(input_line, sizeof(input_line), stdin)!= NULL) {
        num_tokens = 0;
        memset(tokens, 0, sizeof(tokens));

        char *word = strtok(input_line, ",.!?;:");
        while (word!= NULL) {
            if (strlen(word) >= MIN_TOKEN_LEN) {
                for (i = 0; i < num_tokens; i++) {
                    if (strcmp(tokens[i].token, word) == 0) {
                        tokens[i].is_spam = 1;
                        break;
                    }
                }
                if (i == num_tokens) {
                    tokens[num_tokens].token = strdup(word);
                    tokens[num_tokens].is_spam = is_spam(word);
                    num_tokens++;
                }
            }
            word = strtok(NULL, ",.!?;:");
        }

        for (i = 0; i < num_tokens; i++) {
            if (tokens[i].is_spam) {
                printf("%s ", tokens[i].token);
            }
        }
        printf("\n");
    }

    return 0;
}