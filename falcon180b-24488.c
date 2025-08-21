//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 100

typedef struct WORD {
    char text[MAX_WORD_LENGTH];
    int count;
} Word;

typedef struct SENTENCE {
    Word words[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

void initialize_word(Word* word) {
    word->count = 0;
    word->text[0] = '\0';
}

void initialize_sentence(Sentence* sentence) {
    for (int i = 0; i < MAX_SENTENCE_LENGTH; i++) {
        initialize_word(&sentence->words[i]);
    }
    sentence->length = 0;
}

void add_word(Sentence* sentence, char* word_text) {
    for (int i = 0; i < sentence->length; i++) {
        if (strcmp(sentence->words[i].text, word_text) == 0) {
            sentence->words[i].count++;
            return;
        }
    }
    strcpy(sentence->words[sentence->length].text, word_text);
    sentence->words[sentence->length].count = 1;
    sentence->length++;
}

void print_word(Word* word) {
    printf("%s: %d\n", word->text, word->count);
}

void print_sentence(Sentence* sentence) {
    for (int i = 0; i < sentence->length; i++) {
        print_word(&sentence->words[i]);
    }
}

int main() {
    char text[MAX_SENTENCE_LENGTH];
    Sentence sentence;
    initialize_sentence(&sentence);

    printf("Enter a sentence:\n");
    fgets(text, MAX_SENTENCE_LENGTH, stdin);

    char* word = strtok(text, " ");
    while (word!= NULL) {
        add_word(&sentence, word);
        word = strtok(NULL, " ");
    }

    printf("Frequency of words in the sentence:\n");
    print_sentence(&sentence);

    return 0;
}