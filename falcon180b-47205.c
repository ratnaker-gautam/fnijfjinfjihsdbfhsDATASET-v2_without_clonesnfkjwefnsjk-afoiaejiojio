//Falcon-180B DATASET v1.0 Category: Educational ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define MAX_PARAGRAPH_LENGTH 10000

// Function to count the number of words in a sentence
int count_words(char* sentence) {
    int count = 0;
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to count the number of sentences in a paragraph
int count_sentences(char* paragraph) {
    int count = 0;
    char* sentence = strtok(paragraph, ".");
    while (sentence!= NULL) {
        count++;
        sentence = strtok(NULL, ".");
    }
    return count;
}

// Function to count the number of paragraphs in a text file
int count_paragraphs(FILE* file) {
    int count = 0;
    char buffer[MAX_PARAGRAPH_LENGTH];
    while (fgets(buffer, MAX_PARAGRAPH_LENGTH, file)!= NULL) {
        if (buffer[strlen(buffer) - 1] == '\n') {
            count++;
        }
    }
    return count;
}

// Function to print the statistics of a text file
void print_stats(FILE* file) {
    int num_words = 0, num_sentences = 0, num_paragraphs = 0;
    char buffer[MAX_PARAGRAPH_LENGTH];
    while (fgets(buffer, MAX_PARAGRAPH_LENGTH, file)!= NULL) {
        num_paragraphs++;
        char* sentence = strtok(buffer, ".");
        while (sentence!= NULL) {
            num_sentences++;
            int word_count = count_words(sentence);
            num_words += word_count;
            sentence = strtok(NULL, ".");
        }
    }
    printf("Number of words: %d\n", num_words);
    printf("Number of sentences: %d\n", num_sentences);
    printf("Number of paragraphs: %d\n", num_paragraphs);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", argv[1]);
        return 1;
    }
    print_stats(file);
    fclose(file);
    return 0;
}