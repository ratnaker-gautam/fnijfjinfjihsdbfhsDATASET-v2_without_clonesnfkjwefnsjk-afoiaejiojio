//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 100
#define SENTENCE_DELIMITERS "?.!;"

// Function to remove punctuations from a sentence
void remove_punctuations(char* sentence) {
    int i = 0;
    while (sentence[i]!= '\0') {
        if (strchr(SENTENCE_DELIMITERS, tolower(sentence[i])) == NULL) {
            sentence[i] = tolower(sentence[i]);
        }
        i++;
    }
}

// Function to split a paragraph into sentences
void split_paragraph(char* paragraph, char* sentences[]) {
    int sentence_count = 0;
    char* sentence = (char*) malloc(MAX_SENTENCE_LENGTH * sizeof(char));
    char* token = strtok(paragraph, SENTENCE_DELIMITERS);

    while (token!= NULL) {
        strcpy(sentence, token);
        remove_punctuations(sentence);
        sentences[sentence_count] = sentence;
        sentence_count++;
        token = strtok(NULL, SENTENCE_DELIMITERS);
    }
}

// Function to generate a summary of a paragraph
void generate_summary(char* paragraph, int max_sentences, char* summary[]) {
    char* sentences[MAX_SENTENCE_LENGTH];
    int sentence_count = 0;
    split_paragraph(paragraph, sentences);

    int summary_sentence_count = 0;
    for (int i = 0; i < sentence_count && summary_sentence_count < max_sentences; i++) {
        if (strlen(sentences[i]) > 0) {
            summary[summary_sentence_count] = sentences[i];
            summary_sentence_count++;
        }
    }
}

int main() {
    char paragraph[] = "The quick brown fox jumps over the lazy dog.";
    char summary[MAX_SENTENCE_LENGTH];
    generate_summary(paragraph, 2, summary);

    for (int i = 0; i < strlen(summary); i++) {
        printf("%s ", summary[i]);
    }

    return 0;
}