//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

struct word_t {
    char word[MAX_WORD_LEN];
    int count;
};

struct word_t words[MAX_WORDS];
int num_words = 0;

void add_word(char *word) {
    int i;
    struct word_t *w;
    for (i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        printf("Error: too many words\n");
        exit(1);
    }
    w = &words[num_words];
    strcpy(w->word, word);
    w->count = 1;
    num_words++;
}

void print_words() {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char line[1000];
    char *word;
    while (fgets(line, sizeof(line), stdin)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            add_word(word);
            word = strtok(NULL, ",.?!;:");
        }
    }
    print_words();
    return 0;
}