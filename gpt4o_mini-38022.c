//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SENTENCE_LENGTH 100
#define MAX_SENTENCES 100

// Structure to hold each sentence and its respective word count
typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int word_count;
} Sentence;

// Function to count the number of words in a sentence
int count_words(const char *sentence) {
    int count = 0;
    char temp[MAX_SENTENCE_LENGTH];
    strcpy(temp, sentence);
    
    char *token = strtok(temp, " ");
    while (token != NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

// Function to summarize the input text, extracting the most significant sentences
void summarize_text(const char *text, Sentence *sentences, int *num_sentences) {
    *num_sentences = 0;

    // Split text into sentences
    char *text_copy = strdup(text);
    char *sentence = strtok(text_copy, ".!?");

    while (sentence != NULL && *num_sentences < MAX_SENTENCES) {
        // Storing the sentence and its word count
        strcpy(sentences[*num_sentences].sentence, sentence);
        sentences[*num_sentences].word_count = count_words(sentence);
        (*num_sentences)++;
        sentence = strtok(NULL, ".!?");
    }

    free(text_copy);
}

// Function to print the summarized text
void print_summary(Sentence *sentences, int num_sentences) {
    printf("\n--- Summary ---\n");
    for (int i = 0; i < num_sentences; i++) {
        printf("%s. (Word count: %d)\n", sentences[i].sentence, sentences[i].word_count);
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;

    // Inputting the text to be summarized
    printf("Enter the text you want to summarize (max %d characters):\n", MAX_TEXT_LENGTH - 1);
    fgets(text, MAX_TEXT_LENGTH, stdin);

    // Removing trailing newline character from fgets
    text[strcspn(text, "\n")] = 0;

    // Summarizing the text
    summarize_text(text, sentences, &num_sentences);

    // Print the summary
    print_summary(sentences, num_sentences);

    return 0;
}