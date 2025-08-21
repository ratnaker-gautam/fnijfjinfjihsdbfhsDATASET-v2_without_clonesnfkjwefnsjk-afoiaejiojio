//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000
#define MAX_WORD_SIZE 50
#define MAX_WORD_COUNT 100
#define MAX_SENTENCE_SIZE 200

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

void split_sentence(char* sentence, char** words) {
    int num_words = 0;
    char* token = strtok(sentence, " ");
    while (token!= NULL) {
        words[num_words++] = token;
        token = strtok(NULL, " ");
    }
}

void count_words(char** words, int num_words, WordCount* word_counts) {
    for (int i = 0; i < num_words; i++) {
        int found = 0;
        for (int j = 0; j < MAX_WORD_COUNT; j++) {
            if (strcmp(words[i], word_counts[j].word) == 0) {
                word_counts[j].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(word_counts[MAX_WORD_COUNT - 1].word, words[i]);
            word_counts[MAX_WORD_COUNT - 1].count = 1;
        }
    }
}

void print_word_counts(WordCount* word_counts, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    char line[MAX_LINE_SIZE];
    char sentence[MAX_SENTENCE_SIZE];
    char* words[MAX_WORD_COUNT];
    WordCount word_counts[MAX_WORD_COUNT];
    int num_words = 0;

    while (fgets(line, MAX_LINE_SIZE, stdin)!= NULL) {
        strcpy(sentence, line);
        num_words = 0;
        split_sentence(sentence, words);
        count_words(words, num_words, word_counts);
        printf("Word counts for sentence '%s':\n", sentence);
        print_word_counts(word_counts, num_words);
    }

    return 0;
}