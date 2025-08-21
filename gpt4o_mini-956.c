//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SENTENCES 100
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char *sentences[MAX_SENTENCES];
    int sentence_count;
} Text;

// Function to remove punctuation from a string
void remove_punctuation(char *str) {
    char *src = str, *dst = str;
    while (*src) {
        if (!ispunct(*src) || *src == '\'') {
            *dst++ = *src;
        }
        src++;
    }
    *dst = '\0';
}

// Function to split text into sentences
void split_into_sentences(const char *text, Text *text_structure) {
    char *sentence = strtok(strdup(text), ".!?");
    int count = 0;
    
    while (sentence != NULL && count < MAX_SENTENCES) {
        text_structure->sentences[count] = strdup(sentence);
        count++;
        sentence = strtok(NULL, ".!?");
    }
    text_structure->sentence_count = count;
}

// Function to split a sentence into words
void split_into_words(const char *sentence, char words[MAX_WORDS][MAX_WORD_LENGTH], int *word_count) {
    char *word = strtok(strdup(sentence), " ");
    int count = 0;

    while (word != NULL && count < MAX_WORDS) {
        strcpy(words[count], word);
        count++;
        word = strtok(NULL, " ");
    }
    *word_count = count;
}

// Function to calculate the importance of a sentence based on the number of unique words it contains
int calculate_sentence_importance(const char *sentence) {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int word_count = 0;

    split_into_words(sentence, words, &word_count);
    
    // Use a simple metric for importance - unique word count
    int unique_count = 0;
    for (int i = 0; i < word_count; i++) {
        int is_unique = 1;
        for (int j = 0; j < i; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                is_unique = 0;
                break;
            }
        }
        if (is_unique) {
            unique_count++;
        }
    }
    return unique_count;
}

// Function to summarize the text
void summarize_text(Text *text_structure, char *summary[], int *summary_count) {
    int max_importance = 0;
    int importance[MAX_SENTENCES];

    // Calculate importance for each sentence
    for (int i = 0; i < text_structure->sentence_count; i++) {
        importance[i] = calculate_sentence_importance(text_structure->sentences[i]);
        if (importance[i] > max_importance) {
            max_importance = importance[i];
        }
    }

    // Select high-importance sentences for summary
    *summary_count = 0;
    for (int i = 0; i < text_structure->sentence_count; i++) {
        if (importance[i] >= max_importance / 2) {
            summary[*summary_count] = text_structure->sentences[i];
            (*summary_count)++;
        }
    }
}

// Main function
int main() {
    char input_text[MAX_TEXT_LENGTH];
    printf("Enter text to summarize (end with newline and type 'END'):\n");
    
    size_t total_length = 0;
    while (fgets(input_text + total_length, MAX_TEXT_LENGTH - total_length, stdin)) {
        if (strcmp(input_text + total_length, "END\n") == 0) {
            input_text[total_length] = '\0'; // terminate text with null character
            break;
        }
        total_length += strlen(input_text + total_length);
    }

    Text text_structure;
    text_structure.sentence_count = 0;
    split_into_sentences(input_text, &text_structure);

    char *summary[MAX_SENTENCES];
    int summary_count = 0;
    summarize_text(&text_structure, summary, &summary_count);

    printf("\nSummary:\n");
    for (int i = 0; i < summary_count; i++) {
        printf("%s. ", summary[i]);
        free(summary[i]); // free memory for summary sentences
    }

    // Clean up allocated memory for sentences
    for (int i = 0; i < text_structure.sentence_count; i++) {
        free(text_structure.sentences[i]); // free memory for original sentences
    }

    return 0;
}