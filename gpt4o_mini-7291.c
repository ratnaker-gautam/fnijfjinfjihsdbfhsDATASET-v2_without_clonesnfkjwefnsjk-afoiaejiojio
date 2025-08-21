//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 10000
#define MAX_SENTENCE_LENGTH 500
#define MAX_SENTENCES 100
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

// Struct to store a sentence and its importance score
typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int score;
} Sentence;

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to remove punctuation from a string
void removePunctuation(char *str) {
    char *src = str, *dst = str;
    while (*src) {
        if (!ispunct((unsigned char)*src) || *src == '-') {
            *dst++ = *src;
        }
        src++;
    }
    *dst = '\0';
}

// Function to split text into sentences
int splitTextIntoSentences(const char *text, Sentence sentences[]) {
    char *sentenceToken;
    char *textCopy = strdup(text);
    int count = 0;

    sentenceToken = strtok(textCopy, ".!?");
    while (sentenceToken != NULL && count < MAX_SENTENCES) {
        strcpy(sentences[count].sentence, sentenceToken);
        sentences[count].score = 0; // Initialize score
        count++;
        sentenceToken = strtok(NULL, ".!?");
    }
    free(textCopy);
    return count;
}

// Function to count words in a sentence
int countWords(const char *sentence) {
    int count = 0;
    const char *p = sentence;

    while (*p) {
        while (*p && isspace((unsigned char)*p)) p++; // Skip spaces
        if (*p) {
            count++;
            while (*p && !isspace((unsigned char)*p)) p++; // Move to next word
        }
    }
    return count;
}

// Function to calculate the score for sentences
void calculateSentenceScores(Sentence sentences[], int sentenceCount) {
    int words[MAX_WORDS] = {0}; // Frequency of words
    int wordCount = 0;
    char word[MAX_WORD_LENGTH];
    
    // Count word frequencies across all sentences
    for (int i = 0; i < sentenceCount; i++) {
        char tempSentence[MAX_SENTENCE_LENGTH];
        strcpy(tempSentence, sentences[i].sentence);
        removePunctuation(tempSentence);
        toLowerCase(tempSentence);

        char *wordToken = strtok(tempSentence, " ");
        while (wordToken != NULL) {
            // Check if the word is already counted
            int found = 0;
            for (int j = 0; j < wordCount; j++) {
                if (strcmp(wordToken, word) == 0) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                strcpy(word, wordToken);
                words[wordCount]++;
                wordCount++;
            }
            wordToken = strtok(NULL, " ");
        }
    }

    // Calculate score for each sentence based on word frequency
    for (int i = 0; i < sentenceCount; i++) {
        int totalWords = countWords(sentences[i].sentence);
        sentences[i].score = totalWords; // Start with word count

        // Adjust score based on frequency of words
        char tempSentence[MAX_SENTENCE_LENGTH];
        strcpy(tempSentence, sentences[i].sentence);
        removePunctuation(tempSentence);
        toLowerCase(tempSentence);

        char *wordToken = strtok(tempSentence, " ");
        while (wordToken != NULL) {
            for (int j = 0; j < wordCount; j++) {
                if (strcmp(wordToken, word) == 0) {
                    sentences[i].score += 1; // Increase score for common words
                }
            }
            wordToken = strtok(NULL, " ");
        }
    }
}

// Function to print the summarized text
void printSummary(Sentence sentences[], int sentenceCount, int summaryCount) {
    printf("\nSummary:\n");
    for (int i = 0; i < summaryCount; i++) {
        printf("%s.\n", sentences[i].sentence);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    char text[MAX_TEXT_LENGTH];
    fread(text, sizeof(char), MAX_TEXT_LENGTH, file);
    fclose(file);

    Sentence sentences[MAX_SENTENCES];
    int sentenceCount = splitTextIntoSentences(text, sentences);
    calculateSentenceScores(sentences, sentenceCount);

    // Sort sentences by score
    for (int i = 0; i < sentenceCount - 1; i++) {
        for (int j = i + 1; j < sentenceCount; j++) {
            if (sentences[i].score < sentences[j].score) {
                Sentence temp = sentences[i];
                sentences[i] = sentences[j];
                sentences[j] = temp;
            }
        }
    }

    // Print top 5 sentences as summary
    int summaryCount = sentenceCount < 5 ? sentenceCount : 5;
    printSummary(sentences, sentenceCount, summaryCount);

    return 0;
}