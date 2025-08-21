//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 2048
#define MAX_SUMMARY_LENGTH 512
#define MAX_WORD_LENGTH 50
#define MAX_WORDS 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function prototypes
void load_text(char *text, const char *filename);
void extract_words(char *text, char words[MAX_WORDS][MAX_WORD_LENGTH], int *word_count);
void calculate_frequency(char words[MAX_WORDS][MAX_WORD_LENGTH], int word_count, WordFrequency *freq, int *freq_count);
void generate_summary(WordFrequency *freq, int freq_count, char *summary);
void display_summary(const char *summary);

int main() {
    char text[MAX_TEXT_LENGTH];
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    WordFrequency freq[MAX_WORDS];
    char summary[MAX_SUMMARY_LENGTH];
    int word_count = 0, freq_count = 0;

    // Load text from a futuristic file
    load_text(text, "futuristic_text.txt");

    // Extract words from the text
    extract_words(text, words, &word_count);

    // Calculate the frequency of each word
    calculate_frequency(words, word_count, freq, &freq_count);

    // Generate a summary based on word frequency
    generate_summary(freq, freq_count, summary);

    // Display the summary
    display_summary(summary);

    return 0;
}

void load_text(char *text, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Unable to open file: %s\n", filename);
        exit(EXIT_FAILURE);
    }
    
    fread(text, sizeof(char), MAX_TEXT_LENGTH, file);
    fclose(file);
}

void extract_words(char *text, char words[MAX_WORDS][MAX_WORD_LENGTH], int *word_count) {
    char *token = strtok(text, " \n\t.,!?;:\"()[]<>-");
    
    while (token != NULL && *word_count < MAX_WORDS) {
        strcpy(words[*word_count], token);
        (*word_count)++;
        token = strtok(NULL, " \n\t.,!?;:\"()[]<>-");
    }
}

void calculate_frequency(char words[MAX_WORDS][MAX_WORD_LENGTH], int word_count, WordFrequency *freq, int *freq_count) {
    for (int i = 0; i < word_count; i++) {
        int found = 0;
        for (int j = 0; j < *freq_count; j++) {
            if (strcmp(freq[j].word, words[i]) == 0) {
                freq[j].frequency++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(freq[*freq_count].word, words[i]);
            freq[*freq_count].frequency = 1;
            (*freq_count)++;
        }
    }
}

void generate_summary(WordFrequency *freq, int freq_count, char *summary) {
    strcpy(summary, "In a world defined by ");
    
    // Sort by frequency
    for (int i = 0; i < freq_count - 1; i++) {
        for (int j = i + 1; j < freq_count; j++) {
            if (freq[i].frequency < freq[j].frequency) {
                WordFrequency temp = freq[i];
                freq[i] = freq[j];
                freq[j] = temp;
            }
        }
    }

    // Construct a futuristic summary from the highest frequency words
    for (int i = 0; i < freq_count && i < 5; i++) {
        strcat(summary, freq[i].word);
        if (i < 4) {
            strcat(summary, ", ");
        }
    }
    strcat(summary, " shapes the very fabric of reality.");
}

void display_summary(const char *summary) {
    printf("--- Futuristic Text Summary ---\n");
    printf("%s\n", summary);
    printf("-------------------------------\n");
}