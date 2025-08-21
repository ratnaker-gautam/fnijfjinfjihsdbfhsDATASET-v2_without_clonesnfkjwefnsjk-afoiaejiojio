//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SENTENCE_LENGTH 200
#define MAX_SENTENCES 50

typedef struct {
    char sentences[MAX_SENTENCES][MAX_SENTENCE_LENGTH];
    int count;
} Text;

// A function to initialize a Text structure
void initText(Text *text) {
    text->count = 0;
}

// A function to add a sentence to the Text
void addSentence(Text *text, const char *sentence) {
    if (text->count < MAX_SENTENCES) {
        strncpy(text->sentences[text->count], sentence, MAX_SENTENCE_LENGTH - 1);
        text->sentences[text->count][MAX_SENTENCE_LENGTH - 1] = '\0'; // Ensure null termination
        text->count++;
    } else {
        printf("Maximum sentence limit reached!\n");
    }
}

// A simple function to summarize text by returning the first sentence
const char* summarizeText(const Text *text) {
    if (text->count > 0) {
        return text->sentences[0]; // Just take the first sentence for simplicity
    }
    return "";
}

// Function to split text into sentences based on common delimiters
void splitTextIntoSentences(const char *input, Text *text) {
    const char *delimiters = ".!?"; // Define sentence delimiters
    char *sentenceCopy = strdup(input); // Create a modifiable copy of input
    char *token = strtok(sentenceCopy, delimiters); // Split by any of the delimiters

    while (token != NULL) {
        addSentence(text, token); // Add each token as a sentence
        token = strtok(NULL, delimiters); // Continue tokenizing
    }

    free(sentenceCopy); // Clean up
}

// Function to simulate user input of text
void inputText(char *textBuffer, size_t size) {
    printf("Enter your text (max %ld characters):\n", size - 1);
    fgets(textBuffer, size, stdin);
    textBuffer[strcspn(textBuffer, "\n")] = 0; // Remove the newline character
}

// The main function for the summarizer program
int main() {
    Text text;
    char inputBuffer[MAX_TEXT_LENGTH];

    initText(&text); // Initialize the Text structure

    inputText(inputBuffer, sizeof(inputBuffer)); // Get text input from user
    splitTextIntoSentences(inputBuffer, &text); // Split the input into sentences

    printf("\nText Summary:\n");
    printf("%s\n", summarizeText(&text)); // Summarize and print the result

    // A simple enhancement: print all sentences
    printf("\nAll Sentences:\n");
    for (int i = 0; i < text.count; i++) {
        printf("%s\n", text.sentences[i]);
    }

    return 0;
}