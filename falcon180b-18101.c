//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORD_LENGTH 20
#define MAX_WORDS 10

struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct Sentence {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
    struct Word words[MAX_WORDS];
};

void init_sentence(struct Sentence* sentence) {
    for (int i = 0; i < MAX_WORDS; i++) {
        sentence->words[i].word[0] = '\0';
        sentence->words[i].count = 0;
    }
    sentence->length = 0;
}

void add_word(struct Sentence* sentence, char* word) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(sentence->words[i].word, word) == 0) {
            sentence->words[i].count++;
            return;
        }
    }
    strcpy(sentence->words[sentence->length % MAX_WORDS].word, word);
    sentence->words[sentence->length % MAX_WORDS].count = 1;
    sentence->length++;
}

void print_sentence(struct Sentence* sentence) {
    printf("Sentence: %s\n", sentence->sentence);
    for (int i = 0; i < MAX_WORDS; i++) {
        if (sentence->words[i].word[0]!= '\0') {
            printf("Word: %s, Count: %d\n", sentence->words[i].word, sentence->words[i].count);
        }
    }
}

int main() {
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, file)!= NULL) {
        struct Sentence current_sentence;
        init_sentence(&current_sentence);

        char* token = strtok(sentence, " ");
        while (token!= NULL) {
            add_word(&current_sentence, token);
            token = strtok(NULL, " ");
        }

        print_sentence(&current_sentence);
    }

    fclose(file);
    return 0;
}