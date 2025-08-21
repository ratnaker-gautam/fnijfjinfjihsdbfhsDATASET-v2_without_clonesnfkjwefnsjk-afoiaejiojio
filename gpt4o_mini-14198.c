//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SUMMARY_LENGTH 500
#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 200

// Structure to hold a word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function declarations
void preprocess_text(const char *text, char words[MAX_WORD_COUNT][MAX_WORD_LENGTH], int *word_count);
void calculate_word_frequencies(char words[MAX_WORD_COUNT][MAX_WORD_LENGTH], int word_count, WordFrequency word_frequencies[MAX_WORD_COUNT], int *freq_count);
void sort_word_frequencies(WordFrequency word_frequencies[MAX_WORD_COUNT], int freq_count);
void generate_summary(WordFrequency word_frequencies[MAX_WORD_COUNT], int freq_count, char *summary);
void print_summary(const char *summary);

int main() {
    // The input text
    char text[MAX_TEXT_LENGTH] = "In the heart of the city, innovation meets tradition. "
                                  "Here, the old and new coexist seamlessly, creating a vibrant tapestry of cultures and ideas. "
                                  "With every corner turned, there is a story to tell, a lesson to learn. "
                                  "Businesses thrive amidst a rich heritage, fueling the spirit of entrepreneurship. "
                                  "The people, resilient and creative, embody the essence of progress. "
                                  "Together, they weave a narrative of hope and ambition, charting paths for future generations. "
                                  "In every struggle lies a seed of opportunity, and in every leap of faith, a chance for greatness. "
                                  "Thus, the city stands as a monument to human endeavor, a testament to the power of dreams.";

    char words[MAX_WORD_COUNT][MAX_WORD_LENGTH];
    int word_count = 0;

    // Preprocess the text to extract words
    preprocess_text(text, words, &word_count);

    WordFrequency word_frequencies[MAX_WORD_COUNT];
    int freq_count = 0;

    // Calculate word frequencies
    calculate_word_frequencies(words, word_count, word_frequencies, &freq_count);

    // Sort the frequencies in descending order
    sort_word_frequencies(word_frequencies, freq_count);

    // Generate a summary
    char summary[MAX_SUMMARY_LENGTH];
    generate_summary(word_frequencies, freq_count, summary);

    // Print the generated summary
    print_summary(summary);

    return 0;
}

void preprocess_text(const char *text, char words[MAX_WORD_COUNT][MAX_WORD_LENGTH], int *word_count) {
    const char *delimiters = " ,.!?\n";
    char *text_copy = malloc(strlen(text) + 1);
    if (!text_copy) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }
    strcpy(text_copy, text);

    char *token = strtok(text_copy, delimiters);
    while (token != NULL && *word_count < MAX_WORD_COUNT) {
        strcpy(words[*word_count], token);
        (*word_count)++;
        token = strtok(NULL, delimiters);
    }

    free(text_copy);
}

void calculate_word_frequencies(char words[MAX_WORD_COUNT][MAX_WORD_LENGTH], int word_count, 
                                  WordFrequency word_frequencies[MAX_WORD_COUNT], int *freq_count) {
    for (int i = 0; i < word_count; i++) {
        int j;
        for (j = 0; j < *freq_count; j++) {
            if (strcmp(words[i], word_frequencies[j].word) == 0) {
                word_frequencies[j].frequency++;
                break;
            }
        }
        if (j == *freq_count) {
            strcpy(word_frequencies[*freq_count].word, words[i]);
            word_frequencies[*freq_count].frequency = 1;
            (*freq_count)++;
        }
    }
}

void sort_word_frequencies(WordFrequency word_frequencies[MAX_WORD_COUNT], int freq_count) {
    for (int i = 0; i < freq_count - 1; i++) {
        for (int j = 0; j < freq_count - i - 1; j++) {
            if (word_frequencies[j].frequency < word_frequencies[j + 1].frequency) {
                WordFrequency temp = word_frequencies[j];
                word_frequencies[j] = word_frequencies[j + 1];
                word_frequencies[j + 1] = temp;
            }
        }
    }
}

void generate_summary(WordFrequency word_frequencies[MAX_WORD_COUNT], int freq_count, char *summary) {
    summary[0] = '\0';  // Start with an empty summary
    for (int i = 0; i < freq_count && i < 5; i++) { // Top 5 words
        strcat(summary, word_frequencies[i].word);
        strcat(summary, " ");
    }
}

void print_summary(const char *summary) {
    printf("Summary:\n%s\n", summary);
}