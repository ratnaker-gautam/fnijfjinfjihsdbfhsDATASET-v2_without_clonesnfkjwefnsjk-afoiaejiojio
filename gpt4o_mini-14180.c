//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SENTENCES 100
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

// Structure to hold a sentence and its respective word count
typedef struct {
    char sentence[MAX_TEXT_LENGTH];
    int word_count;
} Sentence;

// Function prototypes
int load_text(char *filename, char *text);
void split_sentences(char *text, Sentence *sentences, int *sentence_count);
void count_words(Sentence *sentences, int sentence_count);
void summarize_text(Sentence *sentences, int sentence_count);
void free_resources(Sentence *sentences);

int main() {
    char filename[] = "input.txt"; // Input text file
    char text[MAX_TEXT_LENGTH];
    Sentence sentences[MAX_SENTENCES];
    int sentence_count = 0;

    printf("Loading text from file: %s\n", filename);
    if (load_text(filename, text) == -1) {
        fprintf(stderr, "Error loading text from file.\n");
        return EXIT_FAILURE;
    }

    split_sentences(text, sentences, &sentence_count);
    count_words(sentences, sentence_count);
    summarize_text(sentences, sentence_count);
    free_resources(sentences);

    return EXIT_SUCCESS;
}

// Load text from a file
int load_text(char *filename, char *text) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return -1;
    }
    fread(text, sizeof(char), MAX_TEXT_LENGTH, file);
    fclose(file);
    return 0;
}

// Split text into sentences
void split_sentences(char *text, Sentence *sentences, int *sentence_count) {
    char *token;
    int count = 0;

    // Using '.' as a simple delimiter for sentences
    token = strtok(text, ".");
    while (token != NULL && count < MAX_SENTENCES) {
        strncpy(sentences[count].sentence, token, MAX_TEXT_LENGTH);
        sentences[count].sentence[MAX_TEXT_LENGTH - 1] = '\0'; // Ensure null-termination
        count++;
        token = strtok(NULL, ".");
    }
    *sentence_count = count;
}

// Count the words in each sentence
void count_words(Sentence *sentences, int sentence_count) {
    for (int i = 0; i < sentence_count; i++) {
        char *token;
        int word_count = 0;

        // Split the sentence into words using space as delimiter
        token = strtok(sentences[i].sentence, " ");
        while (token != NULL) {
            word_count++;
            token = strtok(NULL, " ");
        }
        sentences[i].word_count = word_count;
    }
}

// Summarize the text based on sentence length
void summarize_text(Sentence *sentences, int sentence_count) {
    printf("\n--- Text Summary ---\n");
    printf("Total sentences: %d\n", sentence_count);

    int total_words = 0;
    for (int i = 0; i < sentence_count; i++) {
        total_words += sentences[i].word_count;
    }
    printf("Total words: %d\n", total_words);

    printf("\nLong sentences (more than 10 words):\n");
    for (int i = 0; i < sentence_count; i++) {
        if (sentences[i].word_count > 10) {
            printf("Sentence %d: %s (Word count: %d)\n", i + 1, sentences[i].sentence, sentences[i].word_count);
        }
    }
}

// Free resources if needed
void free_resources(Sentence *sentences) {
    // In this implementation there's no dynamic memory allocation
    // However, if the structure grows to use dynamic allocation, 
    // appropriate freeing mechanisms should be implemented here.
}