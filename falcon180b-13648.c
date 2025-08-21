//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_NUM_SENTENCES 1000

// This structure will hold each sentence in the text
typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int sentence_length;
} Sentence;

// This structure will hold the search results
typedef struct {
    int num_results;
    Sentence results[MAX_NUM_SENTENCES];
} SearchResults;

// Function to split a string into sentences
void split_sentences(char* text, Sentence sentences[], int max_sentences) {
    int num_sentences = 0;
    char* current_sentence = strtok(text, ".");
    while (current_sentence!= NULL && num_sentences < max_sentences) {
        strcpy(sentences[num_sentences].sentence, current_sentence);
        sentences[num_sentences].sentence_length = strlen(current_sentence);
        num_sentences++;
        current_sentence = strtok(NULL, ".");
    }
}

// Function to search for a keyword in the sentences
void search_keyword(SearchResults* results, char* keyword) {
    results->num_results = 0;
    int i;
    for (i = 0; i < MAX_NUM_SENTENCES; i++) {
        if (strstr(results->results[i].sentence, keyword)!= NULL) {
            results->results[i].sentence_length = strlen(results->results[i].sentence);
            results->num_results++;
        }
    }
}

// Function to display the search results
void display_results(SearchResults* results) {
    int i;
    for (i = 0; i < results->num_results; i++) {
        printf("%s (%d characters)\n", results->results[i].sentence, results->results[i].sentence_length);
    }
}

int main() {
    char text[MAX_SENTENCE_LENGTH * MAX_NUM_SENTENCES];
    Sentence sentences[MAX_NUM_SENTENCES];
    SearchResults results;

    // Read in the text
    printf("Enter the text to search:\n");
    fgets(text, MAX_SENTENCE_LENGTH * MAX_NUM_SENTENCES, stdin);

    // Split the text into sentences
    split_sentences(text, sentences, MAX_NUM_SENTENCES);

    // Get the keyword to search for
    char keyword[MAX_SENTENCE_LENGTH];
    printf("Enter the keyword to search for:\n");
    fgets(keyword, MAX_SENTENCE_LENGTH, stdin);

    // Search for the keyword in the sentences
    search_keyword(&results, keyword);

    // Display the search results
    printf("Search results:\n");
    display_results(&results);

    return 0;
}