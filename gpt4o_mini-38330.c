//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to hold the text
typedef struct {
    char* content;
    int length;
} Text;

// Function to calculate the frequency of each word in the text
void calculateFrequency(Text* text, int* freq) {
    char* word;
    char* tempText = strdup(text->content); // Duplicate content to avoid modifying original
    char* delimiter = " ,.-;:\n"; // Word delimiters
    word = strtok(tempText, delimiter);
    
    while (word != NULL) {
        for (int i = 0; i < text->length; i++) {
            if (strcasecmp(word, text->content + i) == 0) {
                freq[i]++;
            }
        }
        word = strtok(NULL, delimiter);
    }
    
    free(tempText);
}

// Function to sort the frequency array and get the summarized text
void summarizeText(Text* text, int* freq, char* summary) {
    int maxWords = 100; // Limit to the most common 100 words
    int summaryIndex = 0;

    // Sort words by frequency
    for (int i = 0; i < text->length - 1; i++) {
        for (int j = 0; j < text->length - i - 1; j++) {
            if (freq[j] < freq[j + 1]) {
                // Swap frequencies
                int tempFreq = freq[j];
                freq[j] = freq[j + 1];
                freq[j + 1] = tempFreq;

                // Swap words
                char* tempWord = malloc(strlen(text->content + j) + 1);
                strcpy(tempWord, text->content + j);
                strcpy(text->content + j, text->content + j + 1);
                strcpy(text->content + j + 1, tempWord);
                free(tempWord);
            }
        }
    }
    
    // Build the summary from the sorted array
    for (int i = 0; i < maxWords && i < text->length; i++) {
        if (freq[i] > 0) {
            if (summaryIndex > 0) { // Add space between words
                summary[summaryIndex++] = ' ';
            }
            strcpy(summary + summaryIndex, text->content + i);
            summaryIndex += strlen(text->content + i);
        }
    }
    summary[summaryIndex] = '\0'; // Null-terminate the summary
}

// Main function to execute the program
int main() {
    // Initialize text
    Text text;
    text.content = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat.";
    
    // Simulating word storage for frequency counting
    int wordCount = 100; // Assume a max of 100 unique words
    int* freq = (int*) calloc(wordCount, sizeof(int)); // Frequency array
    text.length = wordCount;

    // Calculate word frequency
    calculateFrequency(&text, freq);

    // Prepare the summary
    char summary[512] = ""; // Buffer for the summary
    summarizeText(&text, freq, summary);

    // Output the original text and the summary
    printf("Original Text:\n%s\n\n", text.content);
    printf("Summary:\n%s\n", summary);

    // Free allocated memory
    free(freq);
    
    return 0;
}