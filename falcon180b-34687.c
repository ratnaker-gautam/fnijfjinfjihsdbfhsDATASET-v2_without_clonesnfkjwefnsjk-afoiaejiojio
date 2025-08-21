//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 100

struct word {
    char text[MAX_WORD_LENGTH];
    int count;
};

struct sentence {
    struct word words[MAX_WORDS];
    int num_words;
};

void init_sentence(struct sentence *sentence) {
    memset(sentence->words, 0, sizeof(sentence->words));
    sentence->num_words = 0;
}

void add_word(struct sentence *sentence, char *word) {
    struct word *target_word = NULL;
    for (int i = 0; i < sentence->num_words; i++) {
        if (strcmp(sentence->words[i].text, word) == 0) {
            target_word = &sentence->words[i];
            break;
        }
    }
    if (target_word == NULL) {
        if (sentence->num_words >= MAX_WORDS) {
            printf("Error: Too many words!\n");
            exit(1);
        }
        strcpy(sentence->words[sentence->num_words].text, word);
        target_word = &sentence->words[sentence->num_words];
        sentence->num_words++;
    }
    target_word->count++;
}

void print_sentence(struct sentence *sentence) {
    for (int i = 0; i < sentence->num_words; i++) {
        printf("%s (%d)\n", sentence->words[i].text, sentence->words[i].count);
    }
}

int main() {
    struct sentence sentence;
    init_sentence(&sentence);
    char buffer[MAX_SENTENCE_LENGTH];
    while (fgets(buffer, sizeof(buffer), stdin)!= NULL) {
        char *word = strtok(buffer, ",.?!;:");
        while (word!= NULL) {
            add_word(&sentence, word);
            word = strtok(NULL, ",.?!;:");
        }
    }
    print_sentence(&sentence);
    return 0;
}