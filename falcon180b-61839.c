//Falcon-180B DATASET v1.0 Category: Text processing ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define MAX_PARAGRAPH_LENGTH 10000

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct sentence_count {
    char sentence[MAX_SENTENCE_LENGTH];
    int count;
};

struct paragraph_count {
    char paragraph[MAX_PARAGRAPH_LENGTH];
    int count;
};

int main() {
    FILE *input_file;
    char input_buffer[MAX_PARAGRAPH_LENGTH];
    char *word;
    char *sentence;
    char *paragraph;
    int word_count = 0;
    int sentence_count = 0;
    int paragraph_count = 0;

    // Open input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read input file and count words, sentences, and paragraphs
    while (fgets(input_buffer, MAX_PARAGRAPH_LENGTH, input_file)!= NULL) {
        paragraph = input_buffer;
        word = strtok(paragraph, " ");
        while (word!= NULL) {
            if (strlen(word) > 0) {
                word_count++;
            }
            word = strtok(NULL, " ");
        }
        sentence = strtok(paragraph, ".");
        while (sentence!= NULL) {
            if (strlen(sentence) > 0) {
                sentence_count++;
            }
            sentence = strtok(NULL, ".");
        }
        paragraph_count++;
    }

    // Print word count
    printf("Word count: %d\n", word_count);

    // Print sentence count
    printf("Sentence count: %d\n", sentence_count);

    // Print paragraph count
    printf("Paragraph count: %d\n", paragraph_count);

    // Close input file
    fclose(input_file);

    return 0;
}