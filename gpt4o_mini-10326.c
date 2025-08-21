//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_WORDS 200
#define MAX_WORD_LENGTH 50

// Structure to hold word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordCount;

// Function prototypes
void split_text_into_words(const char* text, char words[MAX_WORDS][MAX_WORD_LENGTH], int* word_count);
void count_word_frequencies(char words[MAX_WORDS][MAX_WORD_LENGTH], int word_count, WordCount word_counts[MAX_WORDS], int* unique_word_count);
void print_summary(WordCount word_counts[MAX_WORDS], int unique_word_count);
void sort_word_counts(WordCount word_counts[MAX_WORDS], int unique_word_count);

int main() {
    char text[MAX_TEXT_LENGTH];
    
    // Input text from user
    printf("Enter the text to summarize:\n");
    fgets(text, sizeof(text), stdin);
    
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int word_count = 0;
    split_text_into_words(text, words, &word_count);

    WordCount word_counts[MAX_WORDS];
    int unique_word_count = 0;
    
    count_word_frequencies(words, word_count, word_counts, &unique_word_count);
    
    // Sort the word counts in descending order
    sort_word_counts(word_counts, unique_word_count);
    
    // Print the summary
    printf("\nText Summary:\n");
    print_summary(word_counts, unique_word_count);
    
    return 0;
}

// Function to split the input text into words
void split_text_into_words(const char* text, char words[MAX_WORDS][MAX_WORD_LENGTH], int* word_count) {
    char* token;
    char* text_copy = strdup(text); // Duplicate the input text for tokenization
    token = strtok(text_copy, " \n\t,.:;!?-()[]{}\"'"); // Tokenize based on delimiters
    
    while (token != NULL && *word_count < MAX_WORDS) {
        strcpy(words[*word_count], token);
        (*word_count)++;
        token = strtok(NULL, " \n\t,.:;!?-()[]{}\"'");
    }
    
    free(text_copy);
}

// Function to count the frequency of each unique word
void count_word_frequencies(char words[MAX_WORDS][MAX_WORD_LENGTH], int word_count, WordCount word_counts[MAX_WORDS], int* unique_word_count) {
    for (int i = 0; i < word_count; i++) {
        int found = 0;
        
        for (int j = 0; j < *unique_word_count; j++) {
            if (strcmp(words[i], word_counts[j].word) == 0) {
                word_counts[j].frequency++;
                found = 1;
                break;
            }
        }
        
        if (!found) {
            strcpy(word_counts[*unique_word_count].word, words[i]);
            word_counts[*unique_word_count].frequency = 1;
            (*unique_word_count)++;
        }
    }
}

// Function to print the summarized word counts
void print_summary(WordCount word_counts[MAX_WORDS], int unique_word_count) {
    for (int i = 0; i < unique_word_count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].frequency);
    }
}

// Function to sort the word counts based on frequency
void sort_word_counts(WordCount word_counts[MAX_WORDS], int unique_word_count) {
    for (int i = 0; i < unique_word_count - 1; i++) {
        for (int j = 0; j < unique_word_count - i - 1; j++) {
            if (word_counts[j].frequency < word_counts[j + 1].frequency) {
                WordCount temp = word_counts[j];
                word_counts[j] = word_counts[j + 1];
                word_counts[j + 1] = temp;
            }
        }
    }
}