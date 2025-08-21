//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void word_count(char* text, WordCount words[], int num_words) {
    char* token = strtok(text, ",.?!;:");
    while (token!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == num_words) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Too many unique words.\n");
                exit(1);
            }
            strcpy(words[num_words].word, token);
            words[num_words].count = 1;
            num_words++;
        }
        token = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(WordCount words[], int num_words) {
    printf("Word Counts:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char input_text[10000];
    printf("Enter some text: ");
    fgets(input_text, sizeof(input_text), stdin);

    WordCount words[MAX_WORDS];
    int num_words = 0;

    word_count(input_text, words, num_words);
    print_word_counts(words, num_words);

    return 0;
}