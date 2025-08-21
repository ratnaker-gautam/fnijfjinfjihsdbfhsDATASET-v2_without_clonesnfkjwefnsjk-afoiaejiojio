//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 255

// Define the maximum number of words in a sentence
#define MAX_SENTENCE_LENGTH 1000

// Define the maximum number of sentences in a text
#define MAX_TEXT_LENGTH 10000

int main() {
    // Create a new text
    char text[MAX_TEXT_LENGTH];

    // Read the text from the user
    printf("Enter your text to analyze:\n");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    // Split the text into sentences
    char sentences[MAX_SENTENCE_LENGTH][MAX_WORD_LENGTH];
    int numSentences = 0;
    char *sentence = strtok(text, ".!?");
    while (sentence != NULL) {
        strcpy(sentences[numSentences], sentence);
        numSentences++;
        sentence = strtok(NULL, ".!?");
    }

    // Split each sentence into words
    char words[MAX_SENTENCE_LENGTH][MAX_WORD_LENGTH];
    int numWords[MAX_SENTENCE_LENGTH];
    for (int i = 0; i < numSentences; i++) {
        char *word = strtok(sentences[i], " ");
        int numWordsInSentence = 0;
        while (word != NULL) {
            strcpy(words[i][numWordsInSentence], word);
            numWordsInSentence++;
            word = strtok(NULL, " ");
        }
        numWords[i] = numWordsInSentence;
    }

    // Calculate the sentiment of each word
    int sentiment[MAX_SENTENCE_LENGTH][MAX_WORD_LENGTH];
    for (int i = 0; i < numSentences; i++) {
        for (int j = 0; j < numWords[i]; j++) {
            if (strcmp(words[i][j], "good") == 0) {
                sentiment[i][j] = 1;
            } else if (strcmp(words[i][j], "bad") == 0) {
                sentiment[i][j] = -1;
            } else {
                sentiment[i][j] = 0;
            }
        }
    }

    // Calculate the sentiment of each sentence
    int sentenceSentiment[MAX_SENTENCE_LENGTH];
    for (int i = 0; i < numSentences; i++) {
        int sum = 0;
        for (int j = 0; j < numWords[i]; j++) {
            sum += sentiment[i][j];
        }
        sentenceSentiment[i] = sum;
    }

    // Print the sentiment of each sentence
    for (int i = 0; i < numSentences; i++) {
        printf("Sentence %d: %d\n", i + 1, sentenceSentiment[i]);
    }

    return 0;
}