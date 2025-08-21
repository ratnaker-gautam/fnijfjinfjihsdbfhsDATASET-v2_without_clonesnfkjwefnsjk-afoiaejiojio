//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the frequency of each word in a string
int *calculateFrequency(char *str, int *size) {
    char *token;
    int *frequency = (int *)calloc(256, sizeof(int));
    if (frequency == NULL) {
        perror("calloc");
        exit(EXIT_FAILURE);
    }

    // Split the string into tokens and update the frequency count
    token = strtok(str, " ");
    while (token != NULL) {
        frequency[(int)token[0]]++;
        token = strtok(NULL, " ");
    }

    *size = 256;
    return frequency;
}

// Function to find the most frequent character in a string
char findMostFrequentCharacter(char *str) {
    int *frequency = calculateFrequency(str, NULL);
    int maxFrequency = 0;
    char mostFrequentCharacter;
    for (int i = 0; i < 256; i++) {
        if (frequency[i] > maxFrequency) {
            maxFrequency = frequency[i];
            mostFrequentCharacter = (char)i;
        }
    }
    free(frequency);
    return mostFrequentCharacter;
}

// Function to summarize a text
char *summarizeText(char *text, int maxLength) {
    // Split the text into sentences
    char **sentences = (char **)calloc(100, sizeof(char *));
    if (sentences == NULL) {
        perror("calloc");
        exit(EXIT_FAILURE);
    }

    char *sentence;
    int numSentences = 0;
    sentence = strtok(text, ".");
    while (sentence != NULL) {
        sentences[numSentences++] = sentence;
        sentence = strtok(NULL, ".");
    }

    // Find the most frequent character in each sentence
    char *summary = (char *)calloc(maxLength + 1, sizeof(char));
    if (summary == NULL) {
        perror("calloc");
        exit(EXIT_FAILURE);
    }

    int totalLength = 0;
    for (int i = 0; i < numSentences; i++) {
        char mostFrequentCharacter = findMostFrequentCharacter(sentences[i]);
        if (totalLength + 1 + strlen(sentences[i]) <= maxLength) {
            strcat(summary, sentences[i]);
            strcat(summary, " ");
            totalLength += strlen(sentences[i]) + 1;
        } else {
            strcat(summary, "...");
            break;
        }
    }

    for (int i = 0; i < numSentences; i++) {
        free(sentences[i]);
    }
    free(sentences);

    return summary;
}

int main() {
    // Get the text to be summarized
    char text[] = "This is a sample text that we want to summarize. It has multiple sentences and we want to extract the most important ones. We can use a variety of techniques to do this, such as finding the most frequent words or phrases, or by using a machine learning algorithm.";

    // Summarize the text to a maximum length of 50 characters
    char *summary = summarizeText(text, 50);

    // Print the summarized text
    printf("%s", summary);

    free(summary);
    return 0;
}