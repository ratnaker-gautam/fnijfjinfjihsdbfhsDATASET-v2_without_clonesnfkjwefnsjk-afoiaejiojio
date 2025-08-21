//Falcon-180B DATASET v1.0 Category: Text processing ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_sentence(char sentence[MAX_SENTENCE_LENGTH]) {
    char ch;
    int i = 0;

    printf("Enter a sentence: ");
    while ((ch = getchar())!= '\n') {
        if (i >= MAX_SENTENCE_LENGTH - 1) {
            printf("Sentence too long.\n");
            exit(1);
        }
        sentence[i++] = tolower(ch);
    }
    sentence[i] = '\0';
}

void count_words(char sentence[MAX_SENTENCE_LENGTH], WordCount words[MAX_WORD_LENGTH]) {
    char *token;
    int i = 0;

    token = strtok(sentence, " ");
    while (token!= NULL && i < MAX_WORD_LENGTH) {
        strcpy(words[i].word, token);
        words[i].count = 1;
        i++;
        token = strtok(NULL, " ");
    }
}

void print_word_counts(WordCount words[MAX_WORD_LENGTH], int n) {
    int i;

    for (i = 0; i < n; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    WordCount words[MAX_WORD_LENGTH];
    int n;

    read_sentence(sentence);
    count_words(sentence, words);
    n = sizeof(words) / sizeof(WordCount);
    print_word_counts(words, n);

    return 0;
}