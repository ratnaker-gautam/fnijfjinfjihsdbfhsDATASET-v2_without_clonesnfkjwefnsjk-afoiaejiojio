//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initializeWordCounts(WordCount counts[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(counts[i].word, "");
        counts[i].count = 0;
    }
}

bool isValidWord(char* word) {
    int length = strlen(word);
    if (length < 3 || length > MAX_WORD_LENGTH) {
        return false;
    }
    for (int i = 0; i < length; i++) {
        if (!isalpha(word[i])) {
            return false;
        }
    }
    return true;
}

void analyzeSentence(char* sentence, WordCount counts[]) {
    char* token = strtok(sentence, ",.?!;:");
    while (token!= NULL) {
        if (isValidWord(token)) {
            int index = 0;
            while (index < MAX_WORDS && strcmp(counts[index].word, token)!= 0) {
                index++;
            }
            if (index == MAX_WORDS) {
                printf("Error: Too many unique words in the sentence.\n");
                exit(1);
            }
            counts[index].count++;
        }
        token = strtok(NULL, ",.?!;:");
    }
}

void printWordCounts(WordCount counts[]) {
    printf("Word\tCount\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (counts[i].count > 0) {
            printf("%s\t%d\n", counts[i].word, counts[i].count);
        }
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    sentence[strcspn(sentence, "\n")] = '\0';

    WordCount counts[MAX_WORDS];
    initializeWordCounts(counts);

    analyzeSentence(sentence, counts);
    printWordCounts(counts);

    return 0;
}