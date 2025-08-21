//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 10000
#define MAX_SENTENCE_LENGTH 256
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

// Structure to hold words and their frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function prototypes
void load_text(const char *filename, char *text);
void tokenize_text(char *text, char sentences[][MAX_SENTENCE_LENGTH], int *sentence_count);
void count_word_frequency(char sentences[][MAX_SENTENCE_LENGTH], int sentence_count, WordFrequency *word_freq, int *unique_word_count);
void summarize_text(WordFrequency *word_freq, int unique_word_count, char sentences[][MAX_SENTENCE_LENGTH], int sentence_count);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char text[MAX_TEXT_LENGTH] = {0};
    load_text(argv[1], text);

    char sentences[MAX_WORDS][MAX_SENTENCE_LENGTH];
    int sentence_count = 0;

    tokenize_text(text, sentences, &sentence_count);

    WordFrequency word_freq[MAX_WORDS] = {0};
    int unique_word_count = 0;

    count_word_frequency(sentences, sentence_count, word_freq, &unique_word_count);

    summarize_text(word_freq, unique_word_count, sentences, sentence_count);

    return 0;
}

// Load text from a file
void load_text(const char *filename, char *text) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(1);
    }
    
    fread(text, sizeof(char), MAX_TEXT_LENGTH, file);
    fclose(file);
}

// Tokenize text into sentences
void tokenize_text(char *text, char sentences[][MAX_SENTENCE_LENGTH], int *sentence_count) {
    char *token = strtok(text, ".!?");
    while (token != NULL && *sentence_count < MAX_WORDS) {
        strncpy(sentences[*sentence_count], token, MAX_SENTENCE_LENGTH);
        sentences[*sentence_count][MAX_SENTENCE_LENGTH - 1] = '\0'; // Ensure null termination
        (*sentence_count)++;
        token = strtok(NULL, ".!?");
    }
}

// Count frequency of words across all sentences
void count_word_frequency(char sentences[][MAX_SENTENCE_LENGTH], int sentence_count, WordFrequency *word_freq, int *unique_word_count) {
    for (int i = 0; i < sentence_count; i++) {
        char *token = strtok(sentences[i], " ");
        while (token != NULL) {
            // Convert to lowercase for uniformity
            for (int j = 0; token[j]; j++) {
                token[j] = tolower(token[j]);
            }
            int found = 0;
            for (int k = 0; k < *unique_word_count; k++) {
                if (strcmp(word_freq[k].word, token) == 0) {
                    word_freq[k].frequency++;
                    found = 1;
                    break;
                }
            }
            if (!found && *unique_word_count < MAX_WORDS) {
                strncpy(word_freq[*unique_word_count].word, token, MAX_WORD_LENGTH);
                word_freq[*unique_word_count].frequency = 1;
                (*unique_word_count)++;
            }
            token = strtok(NULL, " ");
        }
    }
}

// Summarize the text by selecting sentences based on word frequency
void summarize_text(WordFrequency *word_freq, int unique_word_count, char sentences[][MAX_SENTENCE_LENGTH], int sentence_count) {
    printf("\n--- Text Summary ---\n");
    int max_frequency = 0;

    // Finding maximum frequency of words
    for (int i = 0; i < unique_word_count; i++) {
        if (word_freq[i].frequency > max_frequency) {
            max_frequency = word_freq[i].frequency;
        }
    }

    // Select and print sentences that contain the highest frequency words
    for (int i = 0; i < sentence_count; i++) {
        for (int j = 0; j < unique_word_count; j++) {
            if (strstr(sentences[i], word_freq[j].word) != NULL && word_freq[j].frequency == max_frequency) {
                printf("%s.\n", sentences[i]);
                break; // Print the sentence once
            }
        }
    }
}