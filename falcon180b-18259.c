//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_sentence(char sentence[MAX_SENTENCE_LENGTH]) {
    char c;
    int i = 0;
    while ((c = getchar())!= '\n') {
        if (i >= MAX_SENTENCE_LENGTH - 1) {
            printf("Sentence too long.\n");
            exit(1);
        }
        sentence[i++] = tolower(c);
    }
    sentence[i] = '\0';
}

void count_words(char sentence[MAX_SENTENCE_LENGTH], WordCount words[MAX_SENTENCE_LENGTH]) {
    char *token;
    int i = 0;
    while ((token = strtok(sentence, " "))!= NULL) {
        if (i >= MAX_SENTENCE_LENGTH) {
            printf("Too many words in sentence.\n");
            exit(1);
        }
        strcpy(words[i].word, token);
        words[i].count = 1;
        i++;
    }
}

void print_word_counts(WordCount words[MAX_SENTENCE_LENGTH], int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    WordCount words[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    read_sentence(sentence);

    count_words(sentence, words);

    print_word_counts(words, strlen(sentence));

    return 0;
}