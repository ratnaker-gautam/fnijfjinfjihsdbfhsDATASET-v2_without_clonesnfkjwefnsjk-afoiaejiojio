//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50
#define MAX_SENTENCES 100

typedef struct {
    char *token;
    int length;
} Token;

typedef struct {
    Token tokens[MAX_TOKENS];
    int num_tokens;
} Sentence;

void initialize_sentence(Sentence *s) {
    s->num_tokens = 0;
}

void add_token(Token *t, char *word) {
    t->token = word;
    t->length = strlen(word);
}

void add_sentence(Sentence *s, Token *tokens, int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        add_token(&s->tokens[s->num_tokens], tokens[i].token);
        s->num_tokens++;
    }
}

void print_sentence(Sentence *s) {
    for (int i = 0; i < s->num_tokens; i++) {
        printf("%s ", s->tokens[i].token);
    }
    printf("\n");
}

void extract_tokens(char *sentence, Token *tokens) {
    char *word = strtok(sentence, " ");
    int num_tokens = 0;

    while (word!= NULL) {
        add_token(&tokens[num_tokens], word);
        num_tokens++;
        word = strtok(NULL, " ");
    }
}

int main() {
    FILE *resume;
    char line[MAX_TOKEN_LENGTH];
    char *token;
    Sentence sentences[MAX_SENTENCES];
    int num_sentences = 0;
    int num_tokens;

    resume = fopen("resume.txt", "r");

    if (resume == NULL) {
        printf("Error opening resume file.\n");
        exit(1);
    }

    while (fgets(line, MAX_TOKEN_LENGTH, resume)!= NULL) {
        initialize_sentence(&sentences[num_sentences]);
        num_tokens = 0;

        token = strtok(line, " ");
        while (token!= NULL) {
            add_token(&sentences[num_sentences].tokens[num_tokens], token);
            num_tokens++;
            token = strtok(NULL, " ");
        }

        num_sentences++;
    }

    fclose(resume);

    for (int i = 0; i < num_sentences; i++) {
        print_sentence(&sentences[i]);
    }

    return 0;
}