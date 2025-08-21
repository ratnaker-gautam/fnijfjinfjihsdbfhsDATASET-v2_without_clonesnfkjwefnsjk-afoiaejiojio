//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_SENTENCE_LEN 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

typedef struct {
    char sentence[MAX_SENTENCE_LEN];
    int length;
} Sentence;

void read_sentence(Sentence *sentence) {
    char ch;
    int i = 0;

    while ((ch = fgetc(stdin))!= EOF && i < MAX_SENTENCE_LEN - 1) {
        if (isalpha(ch)) {
            sentence->sentence[i++] = tolower(ch);
        } else if (isspace(ch)) {
            sentence->sentence[i] = '\0';
            sentence->length = i;
            break;
        }
    }
}

void count_words(Sentence *sentence, WordCount *word_counts, int num_word_counts) {
    char *token;
    int i, j;

    token = strtok(sentence->sentence, " ");
    while (token!= NULL) {
        for (i = 0; i < num_word_counts; i++) {
            if (strcmp(token, word_counts[i].word) == 0) {
                word_counts[i].count++;
                break;
            }
        }
        if (i == num_word_counts) {
            if (num_word_counts >= MAX_WORD_LEN) {
                printf("Error: too many unique words.\n");
                exit(1);
            }
            strcpy(word_counts[num_word_counts].word, token);
            word_counts[num_word_counts].count = 1;
            num_word_counts++;
        }
        token = strtok(NULL, " ");
    }
}

void print_word_counts(WordCount *word_counts, int num_word_counts) {
    int i;

    for (i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    Sentence sentence;
    WordCount word_counts[MAX_WORD_LEN];
    int num_word_counts = 0;

    read_sentence(&sentence);
    count_words(&sentence, word_counts, num_word_counts);
    print_word_counts(word_counts, num_word_counts);

    return 0;
}