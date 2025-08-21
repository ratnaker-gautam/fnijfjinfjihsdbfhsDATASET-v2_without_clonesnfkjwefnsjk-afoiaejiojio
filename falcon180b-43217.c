//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50
#define MAX_SENTENCE_LENGTH 200

typedef struct {
    char *word;
    int count;
} WordCount;

typedef struct {
    char *sentence;
    int length;
} Sentence;

void trim(char *str) {
    int i, j;
    for (i = strlen(str) - 1; i >= 0; i--) {
        if (isspace(str[i])) {
            str[i] = '\0';
        } else {
            break;
        }
    }
    for (j = 0; j < strlen(str); j++) {
        if (isspace(str[j])) {
            str[j] = '\0';
        } else {
            break;
        }
    }
}

int compare(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    char input[MAX_SENTENCE_LENGTH];
    Sentence sentence;
    WordCount words[MAX_WORDS];
    int numWords = 0, i;

    printf("Enter a romantic sentence: ");
    fgets(input, MAX_SENTENCE_LENGTH, stdin);
    trim(input);

    sentence.sentence = strdup(input);
    sentence.length = strlen(input);

    char *token = strtok(sentence.sentence, " ");
    while (token!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Too many words in the sentence.\n");
            exit(1);
        }
        trim(token);
        words[numWords].word = strdup(token);
        words[numWords].count = 1;
        numWords++;
        token = strtok(NULL, " ");
    }

    qsort(words, numWords, sizeof(WordCount), compare);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    for (i = 0; i < numWords; i++) {
        free(words[i].word);
    }
    free(sentence.sentence);

    return 0;
}