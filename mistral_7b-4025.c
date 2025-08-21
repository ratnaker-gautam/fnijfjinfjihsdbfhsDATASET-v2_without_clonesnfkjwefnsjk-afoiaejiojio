//MISTRAL-7B DATASET v1.0 Category: Text Summarizer ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define NUM_WORDS_TO_SUMMARIZE 5

// Function to tokenize a sentence into words
void tokenize_sentence(char *sentence, char **words, int *num_words) {
    int current_word = 0;
    char *token = strtok(sentence, " .,?!:;");

    *num_words = 0;

    while (token != NULL) {
        words[current_word++] = token;
        *num_words += 1;

        token = strtok(NULL, " .,?!:;");
    }
}

// Function to calculate the frequency of each word in the input text
void calculate_word_frequency(char **words, int num_words, int *frequencies) {
    for (int i = 0; i < num_words; i++) {
        int word_index = hash(words[i], 10000);
        frequencies[word_index] += 1;
    }
}

// Function to hash a word to an index in the frequency array
int hash(char *word, int array_size) {
    int hash = 0;
    for (int i = 0; i < strlen(word); i++) {
        hash += (int)tolower(word[i]) * (i + 1);
    }
    hash = hash % array_size;
    return hash;
}

// Function to print the summary of the input text
void print_summary(char *text, int *frequencies, int num_words_to_summarize) {
    int num_words = 0;
    char **words = (char **)malloc(MAX_SENTENCE_LENGTH * sizeof(char *));

    tokenize_sentence(text, words, &num_words);
    calculate_word_frequency(words, num_words, frequencies);

    printf("Summary:\n");

    for (int i = 0; i < 10000; i++) {
        if (frequencies[i] > 0) {
            num_words_to_summarize--;
            if (num_words_to_summarize <= 0) {
                printf("%s: %d\n", words[hash(words[i], 10000)], frequencies[i]);
                break;
            }
            continue;
        }
    }

    free(words);
}

int main() {
    char input_text[MAX_SENTENCE_LENGTH] = "Artificial Intelligence is a branch of computer science that deals with the creation of intelligent machines. It is divided into several subfields, including machine learning, natural language processing, robotics, and computer vision.";

    int frequencies[10000] = {0};

    print_summary(input_text, frequencies, NUM_WORDS_TO_SUMMARIZE);

    return 0;
}

// Compile with gcc text_summarizer.c -o text_summarizer