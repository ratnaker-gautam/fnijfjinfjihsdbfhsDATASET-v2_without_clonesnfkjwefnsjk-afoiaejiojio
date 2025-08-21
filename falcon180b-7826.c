//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *word;
    WordFrequency *word_frequency;
    int num_words = 0;
    int max_word_length = 0;
    int i;

    // Initialize word frequency array
    word_frequency = (WordFrequency *)malloc(MAX_WORDS * sizeof(WordFrequency));
    if (word_frequency == NULL) {
        printf("Error: Could not allocate memory for word frequency array\n");
        exit(1);
    }
    for (i = 0; i < MAX_WORDS; i++) {
        word_frequency[i].word[0] = '\0';
        word_frequency[i].count = 0;
    }

    // Open input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file\n");
        exit(1);
    }

    // Read input file
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        word = strtok(line, ",.!?;:\"'");
        while (word!= NULL) {
            if (strlen(word) > MAX_WORD_LENGTH - 1) {
                printf("Error: Word \"%s\" is too long\n", word);
                exit(1);
            }
            if (num_words >= MAX_WORDS) {
                printf("Error: Maximum number of words reached\n");
                exit(1);
            }
            strcpy(word_frequency[num_words].word, word);
            word_frequency[num_words].count++;
            num_words++;
            if (strlen(word) > max_word_length) {
                max_word_length = strlen(word);
            }
            word = strtok(NULL, ",.!?;:\"'");
        }
    }
    fclose(file);

    // Print word frequency
    printf("Word\tFrequency\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_frequency[i].word, word_frequency[i].count);
    }

    // Print maximum word length
    printf("\nMaximum word length: %d\n", max_word_length);

    return 0;
}