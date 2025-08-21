//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

typedef struct {
    Word words[MAX_SENTENCE_LENGTH];
    int count;
} Sentence;

void init_sentence(Sentence* sentence) {
    memset(sentence, 0, sizeof(Sentence));
}

void add_word(Sentence* sentence, const char* word) {
    Word* new_word = &sentence->words[sentence->count];
    strncpy(new_word->word, word, MAX_WORD_LENGTH);
    new_word->length = strlen(word);
    sentence->count++;
}

void print_sentence(const Sentence* sentence) {
    for (int i = 0; i < sentence->count; i++) {
        printf("%s ", sentence->words[i].word);
    }
    printf("\n");
}

int main() {
    Sentence sentence;
    init_sentence(&sentence);

    char input[MAX_SENTENCE_LENGTH];
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)) {
        char* token = strtok(input, " ");
        while (token!= NULL) {
            add_word(&sentence, token);
            token = strtok(NULL, " ");
        }
    }

    print_sentence(&sentence);

    return 0;
}