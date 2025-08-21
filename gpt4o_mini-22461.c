//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 10000
#define MAX_SENTENCES 100
#define MAX_WORDS_IN_SENTENCE 200

// Structure to hold sentence data
typedef struct {
    char sentence[MAX_TEXT_LENGTH];
    int wordCount;
    int importanceScore;
} Sentence;

// Function to tokenize the text into sentences
int tokenizeSentences(char *text, Sentence sentences[]) {
    char *token = strtok(text, ".");
    int totalSentences = 0;

    while (token != NULL && totalSentences < MAX_SENTENCES) {
        strcpy(sentences[totalSentences].sentence, token);
        sentences[totalSentences].wordCount = 0;
        sentences[totalSentences].importanceScore = 0;

        // Count words in the current sentence
        char *word = strtok(token, " ");
        while (word != NULL) {
            sentences[totalSentences].wordCount++;
            word = strtok(NULL, " ");
        }
        totalSentences++;
        token = strtok(NULL, ".");
    }
    return totalSentences;
}

// Function to count the frequency of each word
void calculateWordFrequency(Sentence sentences[], int totalSentences, int wordFrequency[]) {
    for (int i = 0; i < totalSentences; i++) {
        char *word = strtok(sentences[i].sentence, " ");
        while (word != NULL) {
            // Normalize to lower case
            for (int j = 0; word[j]; j++) {
                word[j] = tolower(word[j]);
            }
            // Increment word frequency (A to Z is 26 letters)
            if (isalpha(word[0])) {
                wordFrequency[word[0] - 'a']++;
            }
            word = strtok(NULL, " ");
        }
    }
}

// Function to calculate the importance score of each sentence
void calculateImportanceScores(Sentence sentences[], int totalSentences, int wordFrequency[]) {
    for (int i = 0; i < totalSentences; i++) {
        char *word = strtok(sentences[i].sentence, " ");
        while (word != NULL) {
            for (int j = 0; word[j]; j++) {
                word[j] = tolower(word[j]);
            }
            if (isalpha(word[0])) {
                sentences[i].importanceScore += wordFrequency[word[0] - 'a'];
            }
            word = strtok(NULL, " ");
        }
    }
}

// Function to generate the summary
void generateSummary(Sentence sentences[], int totalSentences) {
    int summaryCount = totalSentences < 3 ? totalSentences : 3; // Pick top 3 sentences
    printf("\nSummary:\n");

    // Simple bubble sort for finding top important sentences
    for (int i = 0; i < totalSentences - 1; i++) {
        for (int j = 0; j < totalSentences - i - 1; j++) {
            if (sentences[j].importanceScore < sentences[j + 1].importanceScore) {
                Sentence temp = sentences[j];
                sentences[j] = sentences[j + 1];
                sentences[j + 1] = temp;
            }
        }
    }

    // Print the most important sentences
    for (int i = 0; i < summaryCount; i++) {
        printf("%s.\n", sentences[i].sentence);
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];
    Sentence sentences[MAX_SENTENCES];
    int wordFrequency[26] = {0}; // 26 letters for frequency count

    printf("Enter your text for summarization (up to 10000 characters):\n");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    int totalSentences = tokenizeSentences(text, sentences);
    calculateWordFrequency(sentences, totalSentences, wordFrequency);
    calculateImportanceScores(sentences, totalSentences, wordFrequency);
    generateSummary(sentences, totalSentences);

    return 0;
}