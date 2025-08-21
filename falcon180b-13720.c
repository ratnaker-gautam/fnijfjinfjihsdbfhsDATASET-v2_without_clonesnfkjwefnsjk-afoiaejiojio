//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCES 1000
#define MAX_WORDS 100

typedef struct {
    char word[MAX_WORDS];
    int count;
} WordCount;

typedef struct {
    char sentence[MAX_SENTENCES];
    int length;
    WordCount *words;
} Sentence;

void init_sentence(Sentence *s) {
    s->length = 0;
    s->words = NULL;
}

void add_word(Sentence *s, char *w) {
    int i;
    for (i = 0; i < s->length; i++) {
        if (strcmp(s->sentence[i], w) == 0) {
            s->words[i].count++;
            return;
        }
    }
    s->length++;
    s->sentence[s->length - 1] = strdup(w);
    s->words = realloc(s->words, sizeof(WordCount) * s->length);
    s->words[s->length - 1].count = 1;
}

void print_sentence(Sentence *s) {
    int i;
    for (i = 0; i < s->length; i++) {
        printf("%s (%d)\n", s->sentence[i], s->words[i].count);
    }
}

void free_sentence(Sentence *s) {
    int i;
    for (i = 0; i < s->length; i++) {
        free(s->sentence[i]);
    }
    free(s->words);
    free(s->sentence);
}

int main() {
    char input[MAX_SENTENCES];
    Sentence sentence;
    init_sentence(&sentence);

    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *word;
        char *token = strtok(input, ",.!?;:");
        while (token!= NULL) {
            word = strtok(token, "\"'");
            if (word!= NULL) {
                add_word(&sentence, word);
            }
            token = strtok(NULL, ",.!?;:");
        }
    }
    print_sentence(&sentence);
    free_sentence(&sentence);
    return 0;
}