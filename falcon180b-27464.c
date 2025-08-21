//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_WORD_LEN 20
#define MAX_EMAIL_LEN 50

typedef struct {
    char *word;
    int count;
} Token;

void tokenize(char *text, Token tokens[], int max_tokens) {
    char *token = strtok(text, ",.?!;:");
    int i = 0;

    while (token!= NULL && i < max_tokens) {
        if (strlen(token) > 0 && strlen(token) <= MAX_WORD_LEN) {
            tokens[i].word = strdup(token);
            tokens[i].count = 1;
            i++;
        }
        token = strtok(NULL, ",.?!;:");
    }
}

int is_spam(Token tokens[], int num_tokens) {
    int spam_score = 0;

    for (int i = 0; i < num_tokens; i++) {
        if (strcasecmp(tokens[i].word, "free") == 0 ||
            strcasecmp(tokens[i].word, "guarantee") == 0 ||
            strcasecmp(tokens[i].word, "earn") == 0 ||
            strcasecmp(tokens[i].word, "money") == 0 ||
            strcasecmp(tokens[i].word, "cash") == 0 ||
            strcasecmp(tokens[i].word, "work") == 0) {
            spam_score += 2;
        } else if (strcasecmp(tokens[i].word, "click") == 0 ||
                   strcasecmp(tokens[i].word, "offer") == 0 ||
                   strcasecmp(tokens[i].word, "now") == 0 ||
                   strcasecmp(tokens[i].word, "limited") == 0 ||
                   strcasecmp(tokens[i].word, "time") == 0) {
            spam_score += 1;
        }
    }

    return spam_score >= 3;
}

int main() {
    char input_text[1000];
    Token tokens[MAX_TOKENS];

    printf("Enter the text to analyze: ");
    fgets(input_text, sizeof(input_text), stdin);

    tokenize(input_text, tokens, MAX_TOKENS);

    int is_spam_result = is_spam(tokens, MAX_TOKENS);

    if (is_spam_result) {
        printf("The text is likely spam.\n");
    } else {
        printf("The text is likely not spam.\n");
    }

    return 0;
}