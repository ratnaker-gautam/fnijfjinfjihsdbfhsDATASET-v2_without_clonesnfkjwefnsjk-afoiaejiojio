//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCES 1000
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *input_file;
    char sentence[MAX_SENTENCES][MAX_SENTENCES];
    int num_sentences = 0;
    char word[MAX_WORD_LENGTH];
    int num_words = 0;
    WordCount word_counts[MAX_WORDS];

    // Open input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read sentences from input file
    while (fgets(sentence[num_sentences], MAX_SENTENCES, input_file)!= NULL) {
        num_sentences++;
    }

    // Close input file
    fclose(input_file);

    // Loop through each sentence
    for (int i = 0; i < num_sentences; i++) {
        char *token = strtok(sentence[i], " ");
        while (token!= NULL) {
            // Convert word to lowercase and remove punctuation
            strcpy(word, token);
            for (int j = 0; j < strlen(word); j++) {
                if (!isalpha(word[j])) {
                    word[j] = '\0';
                }
            }
            // Update word count
            for (int k = 0; k < num_words; k++) {
                if (strcmp(word_counts[k].word, word) == 0) {
                    word_counts[k].count++;
                }
            }
            // Add new word if not already in word_counts array
            for (int k = 0; k < num_words; k++) {
                if (strcmp(word_counts[k].word, word)!= 0) {
                    strcpy(word_counts[num_words].word, word);
                    word_counts[num_words].count = 1;
                    num_words++;
                }
            }
            token = strtok(NULL, " ");
        }
    }

    // Print word counts
    printf("Word Counts:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}