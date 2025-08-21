//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 64
#define MAX_SENTENCE_LEN 256
#define MAX_WORD_COUNT 1000
#define MAX_SENTENCE_COUNT 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

typedef struct {
    char sentence[MAX_SENTENCE_LEN];
    int length;
    WordCount words[MAX_WORD_COUNT];
    int wordCount;
} SentenceCount;

void processSentence(char* sentence, WordCount* wordCounts, int numWordCounts) {
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        int i = 0;
        while (i < numWordCounts && strcmp(word, wordCounts[i].word)!= 0) {
            i++;
        }
        if (i == numWordCounts) {
            if (numWordCounts == MAX_WORD_COUNT) {
                printf("Too many unique words in sentence.\n");
                exit(1);
            }
            strcpy(wordCounts[numWordCounts].word, word);
            numWordCounts++;
        }
        wordCounts[i].count++;
        word = strtok(NULL, " ");
    }
}

void printWordCounts(WordCount* wordCounts, int numWordCounts) {
    for (int i = 0; i < numWordCounts; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char input[MAX_SENTENCE_LEN];
    SentenceCount sentenceCounts[MAX_SENTENCE_COUNT];
    int numSentences = 0;

    // Read input from user
    while (fgets(input, MAX_SENTENCE_LEN, stdin)!= NULL) {
        // Process each sentence
        char* sentence = strtok(input, ".");
        while (sentence!= NULL) {
            // Initialize word counts for this sentence
            WordCount wordCounts[MAX_WORD_COUNT];
            int numWordCounts = 0;

            // Process words in sentence
            processSentence(sentence, wordCounts, numWordCounts);

            // Add sentence to overall counts
            strcpy(sentenceCounts[numSentences].sentence, input);
            sentenceCounts[numSentences].length = strlen(input);
            sentenceCounts[numSentences].wordCount = numWordCounts;
            for (int i = 0; i < numWordCounts; i++) {
                strcpy(sentenceCounts[numSentences].words[i].word, wordCounts[i].word);
                sentenceCounts[numSentences].words[i].count = wordCounts[i].count;
            }
            numSentences++;

            // Move to next sentence
            sentence = strtok(NULL, ".");
        }
    }

    // Print word counts for each sentence
    for (int i = 0; i < numSentences; i++) {
        printf("Sentence %d:\n", i + 1);
        printf("Length: %d\n", sentenceCounts[i].length);
        printf("Word Count: %d\n", sentenceCounts[i].wordCount);
        printWordCounts(sentenceCounts[i].words, sentenceCounts[i].wordCount);
        printf("\n");
    }

    return 0;
}