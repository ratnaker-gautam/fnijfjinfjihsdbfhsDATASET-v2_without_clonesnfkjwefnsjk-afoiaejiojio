//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024
#define MAX_SENTENCES 100
#define MAX_WORDS 200
#define MAX_WORD_LENGTH 20

// Function to compare sentences based on length
int compare(const void* a, const void* b) {
    return strlen(*(const char**)a) - strlen(*(const char**)b);
}

// Function to tokenize the text into sentences
void tokenize_sentences(char* text, char sentences[MAX_SENTENCES][MAX_LENGTH], int* sentence_count) {
    char* token = strtok(text, ".!?\n");
    *sentence_count = 0;

    while (token != NULL && *sentence_count < MAX_SENTENCES) {
        // Remove leading and trailing spaces
        while (isspace((unsigned char)*token)) token++;
        char* end = token + strlen(token) - 1;
        while (end > token && isspace((unsigned char)*end)) *end-- = '\0';

        strcpy(sentences[*sentence_count], token);
        (*sentence_count)++;
        token = strtok(NULL, ".!?\n");
    }
}

// Function to summarize the text by selecting the longest sentences
void summarize_text(char sentences[MAX_SENTENCES][MAX_LENGTH], int sentence_count) {
    char* summary[MAX_SENTENCES];
    int summary_count = 0;

    // Allocate memory for summaries from sentences
    for (int i = 0; i < sentence_count; i++) {
        summary[i] = sentences[i];
    }

    // Sort sentences based on their lengths (longest first)
    qsort(summary, sentence_count, sizeof(char*), compare);

    // Print the top 3 longest sentences as summary
    printf("\n--- Post-Apocalyptic Summary ---\n");
    for (int i = 0; i < 3 && i < sentence_count; i++) {
        printf("%s.\n", summary[sentence_count - 1 - i]);
    }
}

// Dummy function to represent the destruction of civilization
void decay() {
    printf("Civilization has crumbled. Only echoes of the past remain...\n");
}

// Function to read the text input
void read_text(char* input_text) {
    printf("In the shadows of dreary ruins, gather your thoughts. What remains of the world?\n");
    printf("Enter text (end with 'END'):\n");

    char buffer[MAX_LENGTH];
    while (1) {
        fgets(buffer, sizeof(buffer), stdin);
        if (strncmp(buffer, "END", 3) == 0) {
            break;
        }
        strcat(input_text, buffer);
    }
}

int main() {
    decay();  // Introduce the grim reality of the world

    // Prepare to collect text input
    char input_text[MAX_LENGTH * MAX_SENTENCES] = {0}; // Large enough for several sentences
    read_text(input_text);

    // Storing sentences for summarization
    char sentences[MAX_SENTENCES][MAX_LENGTH];
    int sentence_count = 0;

    // Tokenize the text into sentences
    tokenize_sentences(input_text, sentences, &sentence_count);

    // Summarize the converted sentences
    summarize_text(sentences, sentence_count);

    return 0;
}