//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 1000
#define MAX_SENTENCE_LENGTH 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORD_LENGTH];
    int num_words;
} Sentence;

void initialize_sentence(Sentence *sentence) {
    int i;
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        sentence->words[i].word[0] = '\0';
        sentence->words[i].count = 0;
    }
    sentence->num_words = 0;
}

void add_word(Sentence *sentence, char *word) {
    int i;
    for (i = 0; i < sentence->num_words; i++) {
        if (strcmp(sentence->words[i].word, word) == 0) {
            sentence->words[i].count++;
            return;
        }
    }
    if (sentence->num_words >= MAX_WORD_LENGTH) {
        printf("Error: Too many words.\n");
        exit(1);
    }
    strcpy(sentence->words[sentence->num_words].word, word);
    sentence->words[sentence->num_words].count = 1;
    sentence->num_words++;
}

void print_sentence(Sentence *sentence) {
    int i;
    for (i = 0; i < sentence->num_words; i++) {
        printf("%s %d\n", sentence->words[i].word, sentence->words[i].count);
    }
}

int main() {
    Sentence sentence;
    initialize_sentence(&sentence);

    char input[MAX_SENTENCE_LENGTH];
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        char *word = strtok(input, " ");
        while (word!= NULL) {
            add_word(&sentence, word);
            word = strtok(NULL, " ");
        }
    }

    print_sentence(&sentence);

    return 0;
}