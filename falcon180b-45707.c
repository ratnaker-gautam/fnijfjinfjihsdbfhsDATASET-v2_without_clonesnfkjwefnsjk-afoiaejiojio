//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct word_t {
    char *name;
    int count;
} word_t;

word_t words[MAX_WORDS];
int num_words = 0;

char *token;
int token_len;

void add_word(char *name) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(name, words[i].name) == 0) {
            words[i].count++;
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        printf("Error: too many words\n");
        exit(1);
    }
    words[num_words].name = strdup(name);
    words[num_words].count = 1;
    num_words++;
}

int main() {
    char input[MAX_WORD_LENGTH];
    char *p;
    int i;

    printf("Enter text to translate:\n");
    fgets(input, MAX_WORD_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    p = strtok(input, " \t\r\n\f\v");
    while (p!= NULL) {
        token = strdup(p);
        token_len = strlen(token);
        for (i = 0; i < token_len; i++) {
            if (isalpha(token[i])) {
                add_word(token);
            }
        }
        p = strtok(NULL, " \t\r\n\f\v");
    }

    printf("Word count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].name, words[i].count);
    }

    return 0;
}