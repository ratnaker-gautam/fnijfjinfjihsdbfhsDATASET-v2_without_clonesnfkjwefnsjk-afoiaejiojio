//Falcon2-11B DATASET v1.0 Category: Text Summarizer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LENGTH 100
#define MAX_SENTENCES 10

// Function to tokenize the input text into words
void tokenize(char* text, char* word) {
    char* token = strtok(text, " \t\n");
    while (token!= NULL) {
        strcpy(word, token);
        token = strtok(NULL, " \t\n");
    }
}

// Function to extract the most important words from the input text
void extract_important_words(char* text, char* words[], int max_words) {
    char word[MAX_LENGTH];
    int i = 0;
    for (int j = 0; j < max_words; j++) {
        tokenize(text, word);
        words[i++] = word;
    }
}

// Function to generate a summary of the input text
void generate_summary(char* text, char* words[], int max_words, int max_sentences, char* summary) {
    char* sentence = NULL;
    int sentence_length = 0;
    int i = 0;
    for (int j = 0; j < max_sentences; j++) {
        sentence_length = 0;
        for (int k = 0; k < max_words; k++) {
            if (i >= strlen(text) || strcmp(words[k], text[i])) {
                break;
            }
            sentence_length++;
            i++;
        }
        strcpy(summary + j * (MAX_LENGTH * max_words), sentence);
        summary[j * (MAX_LENGTH * max_words)] = '\0';
        sentence_length--;
        i--;
    }
}

// Function to write the summary to a new file
void write_summary(char* summary, char* filename) {
    FILE* fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }
    fprintf(fp, "%s", summary);
    fclose(fp);
}

int main(int argc, char** argv) {
    if (argc < 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }
    char* input_file = argv[1];
    char* output_file = argv[2];
    FILE* fp = fopen(input_file, "r");
    if (fp == NULL) {
        perror("Error opening input file");
        exit(1);
    }
    char* text = malloc(MAX_LENGTH * sizeof(char));
    char* words[MAX_SENTENCES][MAX_LENGTH];
    int max_words = 0;
    int max_sentences = 0;
    char summary[MAX_LENGTH * MAX_SENTENCES];
    extract_important_words(text, words, MAX_SENTENCES);
    max_words = strlen(words[0]);
    max_sentences = MAX_SENTENCES;
    generate_summary(text, words, max_words, max_sentences, summary);
    write_summary(summary, output_file);
    free(text);
    fclose(fp);
    return 0;
}