//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void process_text(char *text, WordCount words[], int max_words) {
    char *token;
    int i = 0;
    while ((token = strtok(text, ",.!?;:\"'"))!= NULL) {
        if (i >= max_words) {
            break;
        }
        int j;
        for (j = 0; j < strlen(token); j++) {
            if (!isalpha(token[j])) {
                token[j] = '\0';
            }
        }
        strcpy(words[i].word, token);
        words[i].count = 0;
        i++;
    }
}

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void print_word_counts(WordCount words[], int num_words) {
    qsort(words, num_words, sizeof(WordCount), compare_words);
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char input_text[100000];
    printf("Enter text to analyze: ");
    fgets(input_text, sizeof(input_text), stdin);

    WordCount words[MAX_WORDS];
    int num_words = 0;

    process_text(input_text, words, MAX_WORDS);

    for (int i = 0; i < num_words; i++) {
        if (strlen(words[i].word) > 0) {
            words[i].count++;
        }
    }

    print_word_counts(words, num_words);

    return 0;
}