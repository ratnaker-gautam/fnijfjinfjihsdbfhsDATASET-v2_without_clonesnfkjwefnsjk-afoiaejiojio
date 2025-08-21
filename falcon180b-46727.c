//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 1000

struct word {
    char *word;
    int count;
};

bool is_word(char *word) {
    int len = strlen(word);
    if (len > 0 && isalpha(word[0])) {
        for (int i = 1; i < len; i++) {
            if (!isalpha(word[i])) {
                return false;
            }
        }
        return true;
    }
    return false;
}

void add_word(struct word *words, int num_words, char *word) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (num_words < MAX_WORDS) {
        words[num_words].word = strdup(word);
        words[num_words].count = 1;
        num_words++;
    }
}

void print_words(struct word *words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char line[1024];
    struct word words[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, 1024, stdin)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (is_word(word)) {
                add_word(words, num_words, word);
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    print_words(words, num_words);

    return 0;
}