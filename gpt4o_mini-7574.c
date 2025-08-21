//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1024
#define MAX_SENTENCES 100
#define MAX_WORDS_IN_SENTENCE 50

typedef struct {
    char sentences[MAX_SENTENCES][MAX_TEXT_LENGTH];
    int sentence_count;
} Text;

void init_text(Text *text) {
    text->sentence_count = 0;
}

void add_sentence(Text *text, const char *sentence) {
    if (text->sentence_count < MAX_SENTENCES) {
        strncpy(text->sentences[text->sentence_count], sentence, MAX_TEXT_LENGTH);
        text->sentence_count++;
    } else {
        fprintf(stderr, "Error: Maximum number of sentences reached.\n");
    }
}

void split_into_sentences(char *paragraph, Text *text) {
    char *sentence = strtok(paragraph, ".");
    while (sentence != NULL) {
        // Trim leading spaces
        while (*sentence == ' ') sentence++;

        // Add sentence to text struct
        add_sentence(text, sentence);
        
        // Get the next sentence
        sentence = strtok(NULL, ".");
    }
}

int count_words(const char *sentence) {
    int count = 0;
    char *token;
    char *str = strdup(sentence); // Make a copy of the string to tokenize
    token = strtok(str, " ");
    while (token != NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    free(str); // Free the duplicated string
    return count;
}

void summarize_text(const Text *text) {
    if (text->sentence_count == 0) {
        printf("No sentences to summarize.\n");
        return;
    }

    int average_word_count = 0;
    printf("\nSummary:\n");
    
    for (int i = 0; i < text->sentence_count; i++) {
        int word_count = count_words(text->sentences[i]);
        average_word_count += word_count;

        // Print the sentence if it has more than 5 words
        if (word_count > 5) {
            printf("- %s.\n", text->sentences[i]);
        }
    }
    
    average_word_count /= text->sentence_count;
    printf("\nAverage words per sentence: %d\n", average_word_count);
}

int main() {
    Text text;
    init_text(&text);

    char paragraph[MAX_TEXT_LENGTH];

    printf("Enter a paragraph (max length %d). Type 'END' to finish:\n", MAX_TEXT_LENGTH);
    
    while (1) {
        fgets(paragraph, MAX_TEXT_LENGTH, stdin);
        
        if (strncmp(paragraph, "END", 3) == 0) {
            break;
        }
        
        // Remove the newline character at the end if present
        paragraph[strcspn(paragraph, "\n")] = 0;
        
        split_into_sentences(paragraph, &text);
    }

    summarize_text(&text);

    return 0;
}