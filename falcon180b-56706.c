//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 50
#define MAX_SENTENCE_LEN 200

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void ReadSentence(char* sentence) {
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LEN, stdin);
    sentence[strcspn(sentence, "\n")] = '\0'; // Remove newline character
}

void CountWords(char* sentence, WordCount* wordCounts, int numWords) {
    char* token = strtok(sentence, ",.!?;:");
    while (token!= NULL && numWords < MAX_WORDS) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(token, wordCounts[i].word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }
        if (i == numWords) {
            strcpy(wordCounts[numWords].word, token);
            wordCounts[numWords].count = 1;
            numWords++;
        }
        token = strtok(NULL, ",.!?;:");
    }
}

void PrintWordCounts(WordCount* wordCounts, int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char sentence[MAX_SENTENCE_LEN];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    ReadSentence(sentence);
    CountWords(sentence, wordCounts, numWords);
    PrintWordCounts(wordCounts, numWords);

    return 0;
}