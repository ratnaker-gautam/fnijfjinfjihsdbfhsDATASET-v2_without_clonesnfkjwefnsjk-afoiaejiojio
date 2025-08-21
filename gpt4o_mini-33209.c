//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_SIZE 1024
#define MAX_LINE_SIZE 256
#define MAX_SENTENCES 100

typedef struct {
    char sentence[MAX_LINE_SIZE];
    int wordCount;
} Sentence;

// Function to count words in a given sentence
int countWords(const char *sentence) {
    int count = 0;
    char *token = strtok(strdup(sentence), " ");
    while (token) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

// Function to analyze sentences and summarize them
void summarizeText(const char *text) {
    Sentence sentences[MAX_SENTENCES];
    char *token;
    int sentenceCount = 0;

    // Split text into sentences based on punctuation
    char *textCopy = strdup(text);
    token = strtok(textCopy, ".!?");
    
    while (token && sentenceCount < MAX_SENTENCES) {
        strcpy(sentences[sentenceCount].sentence, token);
        sentences[sentenceCount].wordCount = countWords(token);
        sentenceCount++;
        token = strtok(NULL, ".!?");
    }

    // Sort sentences based on word count (ascending order)
    for (int i = 0; i < sentenceCount - 1; i++) {
        for (int j = 0; j < sentenceCount - i - 1; j++) {
            if (sentences[j].wordCount > sentences[j + 1].wordCount) {
                Sentence temp = sentences[j];
                sentences[j] = sentences[j + 1];
                sentences[j + 1] = temp;
            }
        }
    }

    // Display the summarized text
    printf("\n--- Summary of the Text ---\n");
    for (int i = 0; i < sentenceCount; i++) {
        printf("%d: %s.\n", i + 1, sentences[i].sentence);
    }

    free(textCopy);  // Clean up dynamically allocated memory
}

// Main function
int main() {
    char text[MAX_TEXT_SIZE];

    printf("Sherlock Holmes Text Summarizer\n");
    printf("Please enter your text (max %d characters):\n", MAX_TEXT_SIZE);
    
    // Read multi-line text from standard input
    fgets(text, MAX_TEXT_SIZE, stdin);

    // Handle potentially long input
    while (!strchr(text, '\n')) {
        printf("Please enter a shorter line:\n");
        fgets(text, MAX_TEXT_SIZE, stdin);
    }

    // Output the original text for reference
    printf("\n--- Original Text ---\n%s\n", text);
    
    // Summarize the text
    summarizeText(text);
    
    return 0;
}