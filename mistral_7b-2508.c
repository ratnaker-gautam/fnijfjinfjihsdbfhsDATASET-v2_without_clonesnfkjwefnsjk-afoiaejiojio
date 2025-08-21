//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct Word {
    char word[WORD_LENGTH];
    int count;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

bool is_alphanumeric(char c) {
    return (isalpha(c) || isdigit(c) || c == '_');
}

void process_word(char* word) {
    int i;
    bool found = false;

    for (i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            found = true;
            break;
        }
    }

    if (!found) {
        strcpy(words[num_words].word, word);
        words[num_words].count = 1;
        num_words++;
    }
}

int main() {
    char line[1024];
    char* token;
    int line_length = 0;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        line_length = strlen(line);

        token = strtok(line, " \t\n\r.,;:!?");

        while (token != NULL) {
            if (line_length - strlen(token) < WORD_LENGTH) {
                printf("Warning: word too long - %s\n", token);
                break;
            }

            for (int i = 0; i < strlen(token); i++) {
                token[i] = tolower(token[i]);
            }

            process_word(token);
            token = strtok(NULL, " \t\n\r.,;:!?");
        }
    }

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}