//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100
#define NUM_FEATURES 5000
#define MIN_WORD_LENGTH 2

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

struct WordFrequency word_frequencies[MAX_WORDS];

int num_words = 0;

void add_word(char *word) {
    if (num_words >= MAX_WORDS) {
        printf("Error: too many words\n");
        exit(1);
    }
    strcpy(word_frequencies[num_words].word, word);
    word_frequencies[num_words].frequency = 1;
    num_words++;
}

int main() {
    char word[MAX_WORD_LENGTH];
    char ch;
    int i = 0;
    while ((ch = getchar())!= EOF) {
        if (isalpha(ch)) {
            word[i++] = tolower(ch);
        } else {
            if (i > MIN_WORD_LENGTH) {
                word[i] = '\0';
                add_word(word);
                i = 0;
            }
        }
    }
    if (i > MIN_WORD_LENGTH) {
        word[i] = '\0';
        add_word(word);
    }
    printf("Total words: %d\n", num_words);
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].frequency);
    }
    return 0;
}