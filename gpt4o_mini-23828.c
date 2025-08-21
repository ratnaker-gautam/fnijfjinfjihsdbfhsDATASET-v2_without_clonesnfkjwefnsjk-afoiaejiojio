//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SUMMARY_LENGTH 300
#define MAX_SENTENCES 50
#define MAX_WORD_LENGTH 100

// Function Prototypes
void clean_input(char *text);
int split_into_sentences(char *text, char sentences[][MAX_TEXT_LENGTH]);
void summarize_text(char sentences[][MAX_TEXT_LENGTH], int sentence_count, char *summary);

int main() {
    char text[MAX_TEXT_LENGTH];
    char sentences[MAX_SENTENCES][MAX_TEXT_LENGTH];
    char summary[MAX_SUMMARY_LENGTH];

    printf("Welcome to the Grateful Text Summarizer!\n");
    printf("Please enter the text you wish to summarize (max %d characters):\n", MAX_TEXT_LENGTH);
    fgets(text, sizeof(text), stdin);
    clean_input(text);

    int sentence_count = split_into_sentences(text, sentences);
    
    if (sentence_count > 0) {
        summarize_text(sentences, sentence_count, summary);
        printf("\nYour summarized text is:\n%s\n", summary);
    } else {
        printf("No valid sentences were found in your input.\n");
    }

    return 0;
}

// Function to clean the input text
void clean_input(char *text) {
    for (int i = 0; text[i]; i++) {
        text[i] = tolower(text[i]);
    }
}

// Function to split text into sentences
int split_into_sentences(char *text, char sentences[][MAX_TEXT_LENGTH]) {
    int sentence_count = 0;
    char *token = strtok(text, ".!?");

    while (token != NULL && sentence_count < MAX_SENTENCES) {
        strcpy(sentences[sentence_count++], token);
        token = strtok(NULL, ".!?");
    }

    return sentence_count;
}

// Function to summarize text based on the sentences provided
void summarize_text(char sentences[][MAX_TEXT_LENGTH], int sentence_count, char *summary) {
    char *keyword = "important"; // A keyword for summarization
    strcpy(summary, "");
    
    for (int i = 0; i < sentence_count; i++) {
        if (strstr(sentences[i], keyword) != NULL) {
            strcat(summary, sentences[i]);
            strcat(summary, ". ");
        }
    }

    if (strlen(summary) == 0) {
        // If no important sentences found, take the first two sentences as default summary
        for (int i = 0; i < 2 && i < sentence_count; i++) {
            strcat(summary, sentences[i]);
            strcat(summary, ". ");
        }
    }
}