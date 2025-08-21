//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_SIZE 1000
#define MAX_SENTENCES 100
#define MAX_WORDS 200
#define MAX_WORD_LENGTH 20

// Structure to hold a sentence and its word count
typedef struct {
    char sentence[MAX_TEXT_SIZE];
    int word_count;
} Sentence;

// Function prototypes
void read_text(char *text);
int split_into_sentences(char *text, Sentence *sentences);
int count_words(const char *sentence);
void summarize(Sentence *sentences, int num_sentences);

int main() {
    char text[MAX_TEXT_SIZE];
    Sentence sentences[MAX_SENTENCES];
    int num_sentences;

    // Prompt user for input
    printf("Enter the text (end with EOF (CTRL+D)): \n");
    read_text(text);

    // Split the text into sentences
    num_sentences = split_into_sentences(text, sentences);

    // Summarize the sentences
    summarize(sentences, num_sentences);

    return 0;
}

// Function to read the full text from standard input
void read_text(char *text) {
    int index = 0;
    char ch;

    while ((ch = getchar()) != EOF && index < MAX_TEXT_SIZE - 1) {
        text[index++] = ch;
    }
    text[index] = '\0'; // Null terminate the string
}

// Function to split the text into sentences
int split_into_sentences(char *text, Sentence *sentences) {
    int count = 0;
    char *token = strtok(text, ".!?");

    while (token != NULL && count < MAX_SENTENCES) {
        // Trim leading and trailing whitespace
        while (isspace((unsigned char)*token)) token++;
        int len = strlen(token);
        while (len > 0 && isspace((unsigned char)token[len - 1])) token[--len] = '\0';

        strcpy(sentences[count].sentence, token);
        sentences[count].word_count = count_words(token);
        count++;
        token = strtok(NULL, ".!?");
    }
    return count;
}

// Function to count words in a sentence
int count_words(const char *sentence) {
    int count = 0;
    const char *word = strtok(strdup(sentence), " \t\n");

    while (word != NULL) {
        count++;
        word = strtok(NULL, " \t\n");
    }
    return count;
}

// Function to summarize the sentences
void summarize(Sentence *sentences, int num_sentences) {
    int total_words = 0;
    int total_sentences = num_sentences;

    for (int i = 0; i < num_sentences; i++) {
        total_words += sentences[i].word_count;
    }

    // Calculate average words per sentence
    float average_words = (float)total_words / total_sentences;

    printf("\n--- Summary ---\n");
    printf("Total Sentences: %d\n", total_sentences);
    printf("Total Words: %d\n", total_words);
    printf("Average Words per Sentence: %.2f\n", average_words);
    
    // List the sentences
    printf("\nSentences:\n");
    for (int i = 0; i < num_sentences; i++) {
        printf("%d: %s (Words: %d)\n", i + 1, sentences[i].sentence, sentences[i].word_count);
    }
}