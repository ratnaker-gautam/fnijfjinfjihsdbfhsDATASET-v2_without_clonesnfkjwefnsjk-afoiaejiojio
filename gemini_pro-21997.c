//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 100

// Function to tokenize a sentence into words
char **tokenize(char *sentence, int *num_words) {
    char **words = malloc(MAX_WORDS * sizeof(char *));
    char *word = strtok(sentence, " ");
    int i = 0;
    while (word != NULL) {
        words[i++] = word;
        word = strtok(NULL, " ");
    }
    *num_words = i;
    return words;
}

// Function to calculate the frequency of each word in a sentence
int *calculate_frequency(char **words, int num_words) {
    int *frequency = malloc(MAX_WORDS * sizeof(int));
    for (int i = 0; i < num_words; i++) {
        int count = 0;
        for (int j = 0; j < num_words; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                count++;
            }
        }
        frequency[i] = count;
    }
    return frequency;
}

// Function to find the most frequent word in a sentence
char *find_most_frequent_word(char **words, int num_words, int *frequency) {
    int max_frequency = 0;
    char *most_frequent_word = NULL;
    for (int i = 0; i < num_words; i++) {
        if (frequency[i] > max_frequency) {
            max_frequency = frequency[i];
            most_frequent_word = words[i];
        }
    }
    return most_frequent_word;
}

// Function to summarize a sentence
char *summarize_sentence(char *sentence) {
    int num_words;
    char **words = tokenize(sentence, &num_words);
    int *frequency = calculate_frequency(words, num_words);
    char *most_frequent_word = find_most_frequent_word(words, num_words, frequency);
    char *summary = malloc(MAX_WORD_LENGTH * sizeof(char));
    strcpy(summary, most_frequent_word);
    free(words);
    free(frequency);
    return summary;
}

// Function to summarize a text
char *summarize_text(char *text) {
    char *summary = malloc(MAX_SENTENCES * MAX_WORD_LENGTH * sizeof(char));
    char *sentence = strtok(text, ".");
    int i = 0;
    while (sentence != NULL) {
        char *summarized_sentence = summarize_sentence(sentence);
        strcat(summary, summarized_sentence);
        strcat(summary, ".");
        sentence = strtok(NULL, ".");
        i++;
    }
    return summary;
}

int main() {
    char *text = "This is a text to be summarized. This text is about the importance of text summarization. Text summarization is a technique that helps to reduce the length of a text while preserving its main points. Text summarization can be used in a variety of applications, such as news articles, scientific papers, and legal documents.";
    char *summary = summarize_text(text);
    printf("Summary: %s\n", summary);
    free(summary);
    return 0;
}