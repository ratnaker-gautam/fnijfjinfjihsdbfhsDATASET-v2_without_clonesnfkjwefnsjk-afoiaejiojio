//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 10000
#define MAX_SENTENCE_LENGTH 1000
#define MAX_SUMMARY_LENGTH 5

// Structure to hold individual sentences
typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int word_count;
} Sentence;

// Function to count words in a sentence
int count_words(const char *sentence) {
    int count = 0;
    int in_word = 0;
    
    while (*sentence) {
        if (isspace(*sentence) && in_word) {
            in_word = 0;
        } else if (!isspace(*sentence)) {
            if (!in_word) {
                count++;
                in_word = 1;
            }
        }
        sentence++;
    }
    return count;
}

// Function to split text into sentences
int split_into_sentences(const char *text, Sentence *sentences) {
    int index = 0;
    const char *ptr = text;
    const char *sentence_start = text;
    
    while (*ptr) {
        if (*ptr == '.' || *ptr == '!' || *ptr == '?') {
            size_t len = ptr - sentence_start;
            if (len > 0) {
                strncpy(sentences[index].sentence, sentence_start, len);
                sentences[index].sentence[len] = '\0';
                sentences[index].word_count = count_words(sentences[index].sentence);
                index++;
            }
            sentence_start = ptr + 1; // Move to the next character after the punctuation
        }
        ptr++;
    }

    // Handle the last sentence if present
    if (sentence_start < ptr) {
        size_t len = ptr - sentence_start;
        strncpy(sentences[index].sentence, sentence_start, len);
        sentences[index].sentence[len] = '\0';
        sentences[index].word_count = count_words(sentences[index].sentence);
        index++;
    }
    
    return index; // Return number of sentences found
}

// Function to summarize the text by selecting top sentences based on word count
void summarize_text(Sentence *sentences, int sentence_count, int summary_count) {
    // Sort sentences based on word count
    for (int i = 0; i < sentence_count - 1; i++) {
        for (int j = 0; j < sentence_count - i - 1; j++) {
            if (sentences[j].word_count < sentences[j + 1].word_count) {
                Sentence temp = sentences[j];
                sentences[j] = sentences[j + 1];
                sentences[j + 1] = temp;
            }
        }
    }

    // Print the summary
    printf("SUMMARY:\n");
    for (int i = 0; i < summary_count && i < sentence_count; i++) {
        printf("%s\n", sentences[i].sentence);
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];
    Sentence sentences[MAX_TEXT_LENGTH / 10];
    
    printf("Enter the text to summarize (max %d characters). End with 'END':\n", MAX_TEXT_LENGTH);
    
    // Read user input until "END" is entered
    int text_length = 0;
    while (fgets(text + text_length, MAX_TEXT_LENGTH - text_length, stdin) != NULL) {
        if (strstr(text + text_length, "END") != NULL) {
            // Remove "END" and null-terminate string
            *strstr(text + text_length, "END") = '\0';
            break;
        }
        text_length += strlen(text + text_length);
    }

    // Process the input text
    if (text_length == 0) {
        printf("No text entered.\n");
        return 1;
    }

    int sentence_count = split_into_sentences(text, sentences);
    printf("Total Sentences: %d\n", sentence_count);
    
    summarize_text(sentences, sentence_count, MAX_SUMMARY_LENGTH);
    
    return 0;
}