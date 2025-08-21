//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCES 100
#define MAX_WORDS_PER_SENTENCE 50
#define MAX_WORD_LENGTH 20
#define MAX_SUMMARY_LENGTH 5

typedef struct {
    char sentence[1024];
    int wordCount;
} Sentence;

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function to compare two WordFrequency structs by frequency
int compareFrequency(const void *a, const void *b) {
    return ((WordFrequency *)b)->frequency - ((WordFrequency *)a)->frequency;
}

// Function to tokenize the text into sentences
int tokenizeSentences(char *text, Sentence *sentences) {
    char *token = strtok(text, ".");
    int count = 0;
    while (token != NULL && count < MAX_SENTENCES) {
        strcpy(sentences[count].sentence, token);
        sentences[count].wordCount = 0; // Reset word count
        count++;
        token = strtok(NULL, ".");
    }
    return count; // Return the number of sentences
}

// Function to count word frequencies in sentences
void countWordFrequencies(Sentence *sentences, int sentenceCount, WordFrequency *wordFreq, int *wordCount) {
    for (int i = 0; i < sentenceCount; i++) {
        char *token = strtok(sentences[i].sentence, " ");
        while (token != NULL) {
            // Normalize the word
            for (int j = 0; token[j]; j++) {
                token[j] = tolower(token[j]);
            }
            int found = 0;
            for (int j = 0; j < *wordCount; j++) {
                if (strcmp(wordFreq[j].word, token) == 0) {
                    wordFreq[j].frequency++;
                    found = 1;
                    break;
                }
            }
            if (!found && *wordCount < MAX_WORDS_PER_SENTENCE) {
                strcpy(wordFreq[*wordCount].word, token);
                wordFreq[*wordCount].frequency = 1;
                (*wordCount)++;
            }
            token = strtok(NULL, " ");
        }
    }
}

// Function to generate the summary based on word frequencies
void generateSummary(Sentence *sentences, int sentenceCount, WordFrequency *wordFreq, int wordCount) {
    // Sort words by frequency
    qsort(wordFreq, wordCount, sizeof(WordFrequency), compareFrequency);

    // Create a set to hold selected sentences for the summary
    int selected[MAX_SENTENCES] = {0};
    for (int i = 0; i < MAX_SUMMARY_LENGTH && i < wordCount; i++) {
        char *selectedWord = wordFreq[i].word;

        for (int j = 0; j < sentenceCount; j++) {
            if (strstr(sentences[j].sentence, selectedWord) != NULL) {
                selected[j] = 1; // Mark sentence for selection
            }
        }
    }

    // Output the summary
    printf("\n--- Summary ---\n");
    for (int i = 0; i < sentenceCount; i++) {
        if (selected[i]) {
            printf("%s.\n", sentences[i].sentence);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    char text[1024 * 10]; // Buffer for file content
    fread(text, sizeof(char), sizeof(text) - 1, file);
    fclose(file);
    text[sizeof(text) - 1] = '\0'; // Ensure null termination

    Sentence sentences[MAX_SENTENCES];
    int sentenceCount = tokenizeSentences(text, sentences);

    WordFrequency wordFreq[MAX_WORDS_PER_SENTENCE];
    int wordCount = 0;

    countWordFrequencies(sentences, sentenceCount, wordFreq, &wordCount);
    
    generateSummary(sentences, sentenceCount, wordFreq, wordCount);

    return EXIT_SUCCESS;
}