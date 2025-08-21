//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void initialize_word_frequency(WordFrequency *word_frequency) {
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(word_frequency[i].word, "");
        word_frequency[i].count = 0;
    }
}

void read_file(FILE *file, WordFrequency *word_frequency) {
    char word[MAX_WORD_LENGTH];
    char *token;
    int word_count = 0;

    while (fscanf(file, "%s", word)!= EOF) {
        word_count++;

        // Convert word to lowercase
        for (int i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }

        // Check if word is already in the word_frequency array
        for (int i = 0; i < MAX_WORDS; i++) {
            if (strcmp(word_frequency[i].word, word) == 0) {
                word_frequency[i].count++;
                break;
            }
        }

        // If word is not in the array, add it
        if (strcmp(word_frequency[MAX_WORDS - 1].word, "") == 0) {
            strcpy(word_frequency[MAX_WORDS - 1].word, word);
            word_frequency[MAX_WORDS - 1].count = 1;
        }
    }
}

void print_word_frequency(WordFrequency *word_frequency) {
    printf("Word\tFrequency\n");

    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(word_frequency[i].word, "")!= 0) {
            printf("%s\t%d\n", word_frequency[i].word, word_frequency[i].count);
        }
    }
}

int main() {
    FILE *file;
    char filename[50];
    WordFrequency word_frequency[MAX_WORDS];

    initialize_word_frequency(word_frequency);

    printf("Enter the name of the log file: ");
    scanf("%s", filename);

    file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    read_file(file, word_frequency);

    fclose(file);

    print_word_frequency(word_frequency);

    return 0;
}