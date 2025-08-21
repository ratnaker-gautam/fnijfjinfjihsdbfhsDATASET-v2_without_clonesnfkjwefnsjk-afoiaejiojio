//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 10000
#define MAX_SENTENCE_LENGTH 256
#define MAX_SUMMARY_SENTENCES 5
#define KEYWORDS_LENGTH 10

// Structure to hold individual sentences
typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int score;
} Sentence;

// Function prototypes
void to_lower(char *str);
void extract_sentences(const char *text, Sentence *sentences, int *count);
void score_sentences(Sentence *sentences, int count, const char keywords[][20], int kw_count);
void sort_sentences(Sentence *sentences, int count);
void print_summary(Sentence *sentences, int count);

// Main function
int main() {
    FILE *file;
    char text[MAX_TEXT_LENGTH];
    Sentence sentences[MAX_TEXT_LENGTH / MAX_SENTENCE_LENGTH];
    int sentence_count = 0;

    // Keywords to search in sentences
    const char *keywords[KEYWORDS_LENGTH] = {
        "important", "summary", "notice", "key", "critical", 
        "essential", "highlight", "crucial", "note", "significant"
    };

    // Open the input text file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file.\n");
        return 1;
    }

    // Read the entire text from the file
    fread(text, sizeof(char), MAX_TEXT_LENGTH, file);
    fclose(file);

    // Extract sentences from the text
    extract_sentences(text, sentences, &sentence_count);

    // Score sentences based on keywords
    score_sentences(sentences, sentence_count, (const char (*)[20]) keywords, KEYWORDS_LENGTH);

    // Sort sentences based on their score
    sort_sentences(sentences, sentence_count);

    // Print the summary
    print_summary(sentences, sentence_count);

    return 0;
}

// Function to convert string to lowercase
void to_lower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to extract sentences from the text
void extract_sentences(const char *text, Sentence *sentences, int *count) {
    const char *delimiter = ".!?";
    char *text_copy = strdup(text);
    char *token = strtok(text_copy, delimiter);
    
    while (token != NULL && *count < (MAX_TEXT_LENGTH / MAX_SENTENCE_LENGTH)) {
        strncpy(sentences[*count].sentence, token, MAX_SENTENCE_LENGTH);
        sentences[*count].sentence[MAX_SENTENCE_LENGTH - 1] = '\0'; // Ensure null termination
        sentences[*count].score = 0; // Initialize score
        (*count)++;
        token = strtok(NULL, delimiter);
    }

    free(text_copy);
}

// Function to score sentences based on the presence of keywords
void score_sentences(Sentence *sentences, int count, const char keywords[][20], int kw_count) {
    for (int i = 0; i < count; i++) {
        char temp[MAX_SENTENCE_LENGTH];
        strncpy(temp, sentences[i].sentence, MAX_SENTENCE_LENGTH);
        to_lower(temp);
        
        for (int j = 0; j < kw_count; j++) {
            if (strstr(temp, keywords[j]) != NULL) {
                sentences[i].score++;
            }
        }

        // Increase score based on length of the sentence
        sentences[i].score += strlen(sentences[i].sentence) / 20; // Longer sentences get more score
    }
}

// Function to sort sentences based on score in descending order
void sort_sentences(Sentence *sentences, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (sentences[j].score < sentences[j + 1].score) {
                Sentence temp = sentences[j];
                sentences[j] = sentences[j + 1];
                sentences[j + 1] = temp;
            }
        }
    }
}

// Function to print the summary of the text
void print_summary(Sentence *sentences, int count) {
    printf("Summary:\n");
    for (int i = 0; i < MAX_SUMMARY_SENTENCES && i < count; i++) {
        printf("%d. %s.\n", i + 1, sentences[i].sentence);
    }
}