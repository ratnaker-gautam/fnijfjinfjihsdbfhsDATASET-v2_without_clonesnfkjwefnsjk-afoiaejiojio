//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 100

typedef struct {
    char *word;
    int count;
} Token;

int main() {
    FILE *fp;
    char line[MAX_TOKEN_LEN];
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;

    fp = fopen("spam_words.txt", "r");
    if (fp == NULL) {
        printf("Error opening spam_words.txt\n");
        exit(1);
    }

    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        int len = strlen(line);
        if (len > 0 && line[len-1] == '\n') {
            line[len-1] = '\0';
        }
        tokens[num_tokens].word = strdup(line);
        tokens[num_tokens++].count = 0;
    }

    fclose(fp);

    char *email = "Hello, my name is John and I am interested in buying your product. Please send me more information.";
    int email_len = strlen(email);
    char *word;
    int i, j;

    for (i = 0; i < email_len; i++) {
        if (isalpha(email[i])) {
            word = malloc(MAX_TOKEN_LEN);
            j = 0;
            while (isalpha(email[i])) {
                word[j++] = tolower(email[i]);
                i++;
            }
            word[j] = '\0';

            for (int k = 0; k < num_tokens; k++) {
                if (strcmp(word, tokens[k].word) == 0) {
                    tokens[k].count++;
                }
            }
        }
    }

    for (i = 0; i < num_tokens; i++) {
        if (tokens[i].count > 0) {
            printf("%s: %d\n", tokens[i].word, tokens[i].count);
        }
    }

    for (i = 0; i < num_tokens; i++) {
        free(tokens[i].word);
    }

    return 0;
}