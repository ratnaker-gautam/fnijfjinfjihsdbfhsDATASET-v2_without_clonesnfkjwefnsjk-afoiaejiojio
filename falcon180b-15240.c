//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_t {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct word_t words[MAX_WORDS];
int num_words = 0;

void add_word(char* word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].count++;
            return;
        }
    }
    strcpy(words[num_words].word, word);
    words[num_words].count = 1;
    num_words++;
}

void print_word_counts() {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char** argv) {
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    char* token;

    while (fgets(line, MAX_WORD_LENGTH, stdin)!= NULL) {
        token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            if (isalpha(token[0])) {
                strcpy(word, token);
                add_word(word);
            }
            token = strtok(NULL, ",.!?;:");
        }
    }

    print_word_counts();

    return 0;
}