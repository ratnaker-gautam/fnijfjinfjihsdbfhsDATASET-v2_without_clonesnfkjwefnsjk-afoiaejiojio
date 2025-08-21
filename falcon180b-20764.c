//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define MAX_SENTENCE_LENGTH 1000

typedef struct {
    char *word;
    int count;
} WordCount;

typedef struct {
    WordCount *word_counts;
    int num_words;
} Sentence;

void initialize_sentence(Sentence *sentence) {
    sentence->word_counts = malloc(sizeof(WordCount) * MAX_SENTENCE_LENGTH);
    if (sentence->word_counts == NULL) {
        printf("Error: Failed to allocate memory for sentence.\n");
        exit(1);
    }
    sentence->num_words = 0;
}

void add_word(Sentence *sentence, char *word) {
    if (sentence->num_words >= MAX_SENTENCE_LENGTH) {
        printf("Error: Sentence is too long.\n");
        exit(1);
    }
    WordCount *word_count = &sentence->word_counts[sentence->num_words];
    word_count->word = strdup(word);
    word_count->count = 1;
    sentence->num_words++;
}

void print_sentence(Sentence *sentence) {
    for (int i = 0; i < sentence->num_words; i++) {
        printf("%s: %d\n", sentence->word_counts[i].word, sentence->word_counts[i].count);
    }
}

void free_sentence(Sentence *sentence) {
    for (int i = 0; i < sentence->num_words; i++) {
        free(sentence->word_counts[i].word);
    }
    free(sentence->word_counts);
}

int main() {
    Sentence sentence;
    initialize_sentence(&sentence);
    char *words[] = {"happy", "sad", "mad", "glad", "bad", "sad", "happy", "glad"};
    for (int i = 0; i < sizeof(words) / sizeof(words[0]); i++) {
        add_word(&sentence, words[i]);
    }
    print_sentence(&sentence);
    free_sentence(&sentence);
    return 0;
}