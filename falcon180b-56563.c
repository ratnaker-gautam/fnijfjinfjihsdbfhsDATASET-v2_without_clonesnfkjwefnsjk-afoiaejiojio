//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 20

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

void generate_random_sentence(char *sentence, int length, WordFrequency words[], int num_words) {
    int i;
    for (i = 0; i < length; i++) {
        int word_index = rand() % num_words;
        strncat(sentence, words[word_index].word, 1);
    }
    sentence[length] = '\0';
}

void generate_random_theory(char *theory, int length, WordFrequency words[], int num_words) {
    int i;
    for (i = 0; i < length; i++) {
        int word_index = rand() % num_words;
        strncat(theory, words[word_index].word, 1);
    }
    theory[length] = '\0';
}

int main() {
    WordFrequency words[MAX_WORDS];
    int num_words = 0;

    srand(time(NULL));

    words[num_words].word = "government";
    words[num_words].frequency = 10;
    num_words++;

    words[num_words].word = "conspiracy";
    words[num_words].frequency = 20;
    num_words++;

    words[num_words].word = "cover-up";
    words[num_words].frequency = 5;
    num_words++;

    words[num_words].word = "secret";
    words[num_words].frequency = 15;
    num_words++;

    words[num_words].word = "hidden";
    words[num_words].frequency = 5;
    num_words++;

    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    char sentence[MAX_SENTENCE_LENGTH];
    generate_random_sentence(sentence, MAX_SENTENCE_LENGTH, words, num_words);
    printf("Random sentence: %s\n", sentence);

    char theory[MAX_SENTENCE_LENGTH*2];
    generate_random_theory(theory, MAX_SENTENCE_LENGTH*2, words, num_words);
    printf("Random theory: %s\n", theory);

    return 0;
}