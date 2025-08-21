//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SENTENCES 100
#define MAX_WORDS_PER_SENTENCE 100
#define MAX_WORD_LENGTH 100

// Structure to represent a sentence
typedef struct sentence {
    char words[MAX_WORDS_PER_SENTENCE][MAX_WORD_LENGTH];
    int num_words;
} sentence;

// Structure to represent a text document
typedef struct text_document {
    sentence sentences[MAX_SENTENCES];
    int num_sentences;
} text_document;

// Function to read a text document from a file
text_document* read_text_document(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        return NULL;
    }

    text_document* document = malloc(sizeof(text_document));
    document->num_sentences = 0;

    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        // Split the line into words
        char* words[MAX_WORDS_PER_SENTENCE];
        int num_words = 0;
        char* word = strtok(line, " ,;.:?!");
        while (word != NULL) {
            words[num_words++] = word;
            word = strtok(NULL, " ,;.:?!");
        }

        // Create a new sentence and add it to the document
        sentence* sentence = malloc(sizeof(sentence));
        sentence->num_words = num_words;
        for (int i = 0; i < num_words; i++) {
            strcpy(sentence->words[i], words[i]);
        }
        document->sentences[document->num_sentences++] = *sentence;
    }

    fclose(file);
    return document;
}

// Function to summarize a text document
char* summarize_text_document(text_document* document) {
    // Create an array to store the summary sentences
    char* summary[MAX_SENTENCES];
    int num_summary_sentences = 0;

    // Iterate over the sentences in the document
    for (int i = 0; i < document->num_sentences; i++) {
        sentence* sentence = &document->sentences[i];

        // Check if the sentence is a good candidate for the summary
        bool is_good_candidate = true;
        for (int j = 0; j < sentence->num_words; j++) {
            char* word = sentence->words[j];
            if (strlen(word) < 3 || strcmp(word, "the") == 0 || strcmp(word, "a") == 0 || strcmp(word, "an") == 0) {
                is_good_candidate = false;
                break;
            }
        }

        // If the sentence is a good candidate, add it to the summary
        if (is_good_candidate) {
            summary[num_summary_sentences++] = malloc(sizeof(char) * (strlen(sentence->words[0]) + 1));
            strcpy(summary[num_summary_sentences - 1], sentence->words[0]);
        }
    }

    // Create a string to store the final summary
    char* final_summary = malloc(sizeof(char) * 1024);
    final_summary[0] = '\0';
    for (int i = 0; i < num_summary_sentences; i++) {
        strcat(final_summary, summary[i]);
        strcat(final_summary, " ");
    }

    // Free the memory allocated for the summary sentences
    for (int i = 0; i < num_summary_sentences; i++) {
        free(summary[i]);
    }

    return final_summary;
}

// Function to print the summary of a text document
void print_summary(text_document* document) {
    char* summary = summarize_text_document(document);
    printf("Summary: %s\n", summary);
    free(summary);
}

int main() {
    // Read the text document from a file
    text_document* document = read_text_document("text.txt");
    if (document == NULL) {
        printf("Error reading text document.\n");
        return 1;
    }

    // Print the summary of the text document
    print_summary(document);

    // Free the memory allocated for the text document
    free(document);

    return 0;
}