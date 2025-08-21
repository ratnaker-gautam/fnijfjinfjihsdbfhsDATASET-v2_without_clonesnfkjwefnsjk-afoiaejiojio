//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure for storing the sentences and their lengths
typedef struct {
    char *sentence;
    int length;
} Sentence;

// Function to compare two sentences based on their lengths
int compare(const void *a, const void *b) {
    Sentence *sentenceA = (Sentence *)a;
    Sentence *sentenceB = (Sentence *)b;

    return sentenceB->length - sentenceA->length; // Sort descending by length
}

// Function to extract sentences from the input text
void extract_sentences(const char *text, Sentence **sentences, int *count) {
    const char *delimiters = ".!?";
    char *text_copy = strdup(text); // Duplicate the text for tokenization
    char *token = strtok(text_copy, delimiters);
    
    *count = 0;
    while (token != NULL) {
        *sentences = realloc(*sentences, sizeof(Sentence) * (*count + 1));
        (*sentences)[*count].sentence = strdup(token);
        (*sentences)[*count].length = strlen(token);
        (*count)++;
        token = strtok(NULL, delimiters);
    }
    
    free(text_copy); // Free the duplicated text
}

// Function to summarize the text by selecting top N sentences
void summarize(Sentence *sentences, int count, int N) {
    if (N > count) {
        N = count; // Limit N to the total number of sentences
    }

    // Sort sentences based on length
    qsort(sentences, count, sizeof(Sentence), compare);

    printf("Summary:\n");
    for (int i = 0; i < N; i++) {
        printf("- %s.\n", sentences[i].sentence);
    }
}

// Function to free the allocated memory
void free_memory(Sentence *sentences, int count) {
    for (int i = 0; i < count; i++) {
        free(sentences[i].sentence); // Free each sentence
    }
    free(sentences); // Free the array of sentences
}

int main() {
    char text[] = "Natural Language Processing is a fascinating field. It enables computers to understand human language. Machine learning algorithms have become very powerful. Summarizing information is crucial. Text summarization can help streamline data processing.";
    
    Sentence *sentences = NULL;
    int sentence_count = 0;

    // Extract sentences from the input text
    extract_sentences(text, &sentences, &sentence_count);

    // Set N for the number of summary sentences
    int N = 3;

    // Generate and display the summary
    summarize(sentences, sentence_count, N);

    // Free allocated memory
    free_memory(sentences, sentence_count);
    
    return 0;
}