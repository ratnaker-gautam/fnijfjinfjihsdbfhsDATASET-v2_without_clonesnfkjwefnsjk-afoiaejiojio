//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_SENTENCES 10

// Function to tokenize a sentence into words
char **tokenize(char *sentence, int *num_words) {
    char **words = malloc(sizeof(char *) * MAX_WORDS);
    char *word = strtok(sentence, " ");
    int i = 0;
    while (word != NULL) {
        words[i] = word;
        i++;
        word = strtok(NULL, " ");
    }
    *num_words = i;
    return words;
}

// Function to calculate the frequency of each word in a sentence
int *calculate_frequency(char **words, int num_words) {
    int *frequency = malloc(sizeof(int) * num_words);
    for (int i = 0; i < num_words; i++) {
        frequency[i] = 1;
        for (int j = i + 1; j < num_words; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                frequency[i]++;
                frequency[j] = 0;
            }
        }
    }
    return frequency;
}

// Function to find the most frequent word in a sentence
char *find_most_frequent_word(char **words, int *frequency, int num_words) {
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
    int num_words = 0;
    char **words = tokenize(sentence, &num_words);
    int *frequency = calculate_frequency(words, num_words);
    char *most_frequent_word = find_most_frequent_word(words, frequency, num_words);
    char *summary = malloc(sizeof(char) * (strlen(most_frequent_word) + 1));
    strcpy(summary, most_frequent_word);
    free(words);
    free(frequency);
    return summary;
}

// Function to summarize a text
char *summarize_text(char *text) {
    char **sentences = malloc(sizeof(char *) * MAX_SENTENCES);
    char *sentence = strtok(text, ".");
    int i = 0;
    while (sentence != NULL) {
        sentences[i] = sentence;
        i++;
        sentence = strtok(NULL, ".");
    }
    char *summary = malloc(sizeof(char) * 1000);
    strcpy(summary, "");
    for (int j = 0; j < i; j++) {
        char *sentence_summary = summarize_sentence(sentences[j]);
        strcat(summary, sentence_summary);
        strcat(summary, ". ");
    }
    free(sentences);
    return summary;
}

int main() {
    char *text = "This is a sample text. This text is about text summarization. Text summarization is the process of reducing a text to a shorter version while preserving its main points. Text summarization can be used for a variety of purposes, such as creating abstracts, summaries, and news articles. There are many different algorithms for text summarization, each with its own strengths and weaknesses.";
    char *summary = summarize_text(text);
    printf("Original text:\n%s\n", text);
    printf("Summary:\n%s\n", summary);
    free(summary);
    return 0;
}