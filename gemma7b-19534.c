//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

typedef struct Word {
    char *word;
    int frequency;
} Word;

Word *createWord(char *word, int frequency) {
    Word *newWord = malloc(sizeof(Word));
    newWord->word = strdup(word);
    newWord->frequency = frequency;

    return newWord;
}

void analyzeSentiment(char *text) {
    // Convert text to lowercase and remove punctuation
    char *lowerText = strdup(text);
    char *puncRemovedText = strpbrk(lowerText, "!.?,:()[]|\\");

    // Split text into words
    char *wordPtr = strtok(puncRemovedText, " ");

    // Create a dictionary of words and their frequencies
    Word **words = malloc(MAX_WORDS * sizeof(Word *));
    int wordCount = 0;
    while (wordPtr) {
        char *word = strdup(wordPtr);
        wordPtr = strtok(NULL, " ");

        int frequency = 1;
        for (int i = 0; i < wordCount; i++) {
            if (strcmp(words[i]->word, word) == 0) {
                frequency++;
            }
        }

        words[wordCount++] = createWord(word, frequency);
    }

    // Calculate sentiment based on word frequencies
    int sentiment = 0;
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(words[i]->word, "happy") == 0) {
            sentiment++;
        } else if (strcmp(words[i]->word, "sad") == 0) {
            sentiment--;
        } else if (strcmp(words[i]->word, "angry") == 0) {
            sentiment -= 2;
        }
    }

    // Print sentiment
    printf("Sentiment: %d\n", sentiment);
}

int main() {
    analyzeSentiment("I am happy today.");
    analyzeSentiment("I am sad today.");
    analyzeSentiment("I am angry today.");

    return 0;
}