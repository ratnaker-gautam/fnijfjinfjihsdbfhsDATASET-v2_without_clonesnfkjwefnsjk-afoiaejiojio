//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20
#define MAX_SENTENCE_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int num_words;
} Sentence;

void init_sentence(Sentence* s) {
    s->num_words = 0;
}

void add_word(Sentence* s, char* word) {
    int i;
    for (i = 0; i < s->num_words; i++) {
        if (strcmp(s->words[i].word, word) == 0) {
            s->words[i].count++;
            return;
        }
    }
    if (s->num_words >= MAX_WORDS) {
        fprintf(stderr, "Error: Too many words.\n");
        exit(1);
    }
    strcpy(s->words[s->num_words].word, word);
    s->words[s->num_words].count = 1;
    s->num_words++;
}

void print_sentence(Sentence* s) {
    int i;
    for (i = 0; i < s->num_words; i++) {
        printf("%s: %d\n", s->words[i].word, s->words[i].count);
    }
}

void generate_sentence(Sentence* s, int length) {
    int i;
    char word[MAX_WORD_LEN];
    init_sentence(s);
    srand(time(NULL));
    for (i = 0; i < length; i++) {
        do {
            word[0] = rand() % 26 + 'a';
            word[1] = rand() % 26 + 'a';
            word[2] = '\0';
        } while (isalpha(word[0]) && isalpha(word[1]));
        add_word(s, word);
    }
}

int main() {
    Sentence s;
    int length;
    printf("Enter sentence length: ");
    scanf("%d", &length);
    if (length <= 0 || length > MAX_SENTENCE_LEN) {
        fprintf(stderr, "Error: Invalid sentence length.\n");
        exit(1);
    }
    generate_sentence(&s, length);
    print_sentence(&s);
    return 0;
}