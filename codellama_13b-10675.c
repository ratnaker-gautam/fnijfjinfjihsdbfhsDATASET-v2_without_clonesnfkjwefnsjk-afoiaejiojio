//Code Llama-13B DATASET v1.0 Category: Text Summarizer ; Style: careful
// A unique C Text Summarizer example program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_CHARS 1000

// Structure to store the summary information
typedef struct {
    char sentence[MAX_CHARS];
    int importance;
} Sentence;

// Function to calculate the importance of a sentence
int calculateImportance(char *sentence) {
    int importance = 0;
    char *keywords[] = {"important", "essential", "crucial", "vital"};
    for (int i = 0; i < sizeof(keywords) / sizeof(char *); i++) {
        if (strstr(sentence, keywords[i])) {
            importance++;
        }
    }
    return importance;
}

// Function to sort sentences by importance
int compareImportance(const void *a, const void *b) {
    Sentence *sentence1 = (Sentence *) a;
    Sentence *sentence2 = (Sentence *) b;
    return sentence2->importance - sentence1->importance;
}

// Function to summarize a text
void summarizeText(char *text) {
    // Split the text into sentences
    char *sentences[MAX_SENTENCES];
    char *currentSentence = strtok(text, ".");
    int i = 0;
    while (currentSentence != NULL && i < MAX_SENTENCES) {
        sentences[i++] = currentSentence;
        currentSentence = strtok(NULL, ".");
    }

    // Calculate the importance of each sentence
    Sentence sentenceInfo[MAX_SENTENCES];
    for (int i = 0; i < MAX_SENTENCES; i++) {
        sentenceInfo[i].importance = calculateImportance(sentences[i]);
        strcpy(sentenceInfo[i].sentence, sentences[i]);
    }

    // Sort the sentences by importance
    qsort(sentenceInfo, MAX_SENTENCES, sizeof(Sentence), compareImportance);

    // Print the top 5 most important sentences
    for (int i = 0; i < 5; i++) {
        printf("%s\n", sentenceInfo[i].sentence);
    }
}

int main() {
    char text[] = "This is an example text. It is important to summarize. The main idea is to extract the most important information. The text is long, so it needs to be condensed.";
    summarizeText(text);
    return 0;
}