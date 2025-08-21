//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50

typedef struct {
    char word[MAX_TOKEN_LENGTH];
    int frequency;
} Token;

typedef struct {
    Token tokens[MAX_TOKENS];
    int num_tokens;
} Message;

void initialize_message(Message* message) {
    message->num_tokens = 0;
}

void add_token(Message* message, char* word) {
    Token* token = &message->tokens[message->num_tokens];
    strcpy(token->word, word);
    token->frequency = 1;
    message->num_tokens++;
}

int compare_tokens(const void* a, const void* b) {
    Token* token_a = (Token*)a;
    Token* token_b = (Token*)b;
    return strcmp(token_a->word, token_b->word);
}

void sort_tokens(Message* message) {
    qsort(message->tokens, message->num_tokens, sizeof(Token), compare_tokens);
}

int is_spam(Message* message, float threshold) {
    int num_spam_tokens = 0;
    for (int i = 0; i < message->num_tokens; i++) {
        Token* token = &message->tokens[i];
        if (token->frequency >= threshold) {
            num_spam_tokens++;
        }
    }
    return num_spam_tokens > 0;
}

int main() {
    char input[MAX_TOKEN_LENGTH];
    Message message;
    initialize_message(&message);

    while (fgets(input, MAX_TOKEN_LENGTH, stdin)!= NULL) {
        char* word = strtok(input, " ");
        while (word!= NULL) {
            add_token(&message, word);
            word = strtok(NULL, " ");
        }
    }

    sort_tokens(&message);

    float threshold = 0.1;
    int is_spam_result = is_spam(&message, threshold);

    if (is_spam_result) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }

    return 0;
}