//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 1000
#define MAX_WORDS 10000

// Struct to store each sentence
typedef struct sentence {
    char words[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

// Struct to store all sentences
typedef struct {
    int numSentences;
    Sentence sentences[MAX_SENTENCES];
} Text;

// Function to split a string into words
void splitString(char* str, char* words[], int maxWords) {
    char* token = strtok(str, ",.!?;:");
    int i = 0;
    while (token!= NULL && i < maxWords) {
        strcpy(words[i], token);
        i++;
        token = strtok(NULL, ",.!?;:");
    }
}

// Function to add a sentence to the text
void addSentence(Text* text, char* sentence) {
    if (text->numSentences >= MAX_SENTENCES) {
        printf("Error: Maximum number of sentences reached.\n");
        return;
    }
    strcpy(text->sentences[text->numSentences].words, sentence);
    text->sentences[text->numSentences].length = strlen(sentence);
    text->numSentences++;
}

// Function to print the text summary
void printSummary(Text* text) {
    if (text->numSentences == 0) {
        printf("No text to summarize.\n");
        return;
    }
    int totalWords = 0;
    for (int i = 0; i < text->numSentences; i++) {
        totalWords += text->sentences[i].length;
    }
    int avgWordsPerSentence = totalWords / text->numSentences;
    printf("Total number of sentences: %d\n", text->numSentences);
    printf("Average number of words per sentence: %d\n", avgWordsPerSentence);
}

// Main function
int main() {
    Text text;
    text.numSentences = 0;

    // Read the input text
    FILE* fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }
    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, fp)!= NULL) {
        addSentence(&text, sentence);
    }
    fclose(fp);

    // Print the summary
    printSummary(&text);

    return 0;
}