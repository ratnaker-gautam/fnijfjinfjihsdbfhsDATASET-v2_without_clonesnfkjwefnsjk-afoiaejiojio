//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32

// Structure to hold word and frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function to split a line into words
void split_line(char *line, WordFrequency *words, int num_words) {
    char *token = strtok(line, ",.?!;:");
    int i = 0;

    while (token!= NULL && i < num_words) {
        strncpy(words[i].word, token, MAX_WORD_LENGTH);
        words[i].frequency = 1;
        i++;

        token = strtok(NULL, ",.?!;:");
    }
}

// Function to sort words by frequency
void sort_words(WordFrequency *words, int num_words) {
    for (int i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (words[i].frequency < words[j].frequency) {
                WordFrequency temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

// Function to print word frequencies
void print_frequencies(WordFrequency *words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    WordFrequency words[100]; // Change this value as needed
    int num_words = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        split_line(line, words, num_words);
        num_words++;
    }

    fclose(file);

    sort_words(words, num_words);
    print_frequencies(words, num_words);

    return 0;
}