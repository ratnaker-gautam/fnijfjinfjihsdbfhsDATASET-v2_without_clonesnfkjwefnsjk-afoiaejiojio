//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 100000

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void *a, const void *b) {
    const struct WordFrequency *wordA = a;
    const struct WordFrequency *wordB = b;

    return strcmp(wordA->word, wordB->word);
}

void countWords(char *text, struct WordFrequency *wordFrequencies, int maxWordCount) {
    char *word = strtok(text, ",.?!;:\"'");
    while (word!= NULL && maxWordCount > 0) {
        int wordLength = strlen(word);
        if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
            for (int i = 0; i < wordLength; i++) {
                word[i] = tolower(word[i]);
            }
            struct WordFrequency *existingWord = bsearch(word, wordFrequencies, maxWordCount, sizeof(struct WordFrequency), compareWords);
            if (existingWord == NULL) {
                if (maxWordCount >= MAX_WORD_COUNT) {
                    printf("Warning: Maximum word count exceeded.\n");
                    break;
                }
                strncpy(existingWord->word, word, MAX_WORD_LENGTH);
                existingWord->frequency++;
            } else {
                existingWord->frequency++;
            }
        }
        word = strtok(NULL, ",.?!;:\"'");
        maxWordCount--;
    }
}

void printWordFrequencies(struct WordFrequency *wordFrequencies, int count) {
    qsort(wordFrequencies, count, sizeof(struct WordFrequency), compareWords);
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    char text[1000000];
    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    int maxWordCount = MAX_WORD_COUNT;
    struct WordFrequency wordFrequencies[MAX_WORD_COUNT];

    countWords(text, wordFrequencies, maxWordCount);

    int wordCount = maxWordCount;
    if (wordCount == 0) {
        printf("No words found.\n");
    } else {
        printf("Word frequencies:\n");
        printWordFrequencies(wordFrequencies, wordCount);
    }

    return 0;
}