//Falcon-180B DATASET v1.0 Category: Database querying ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

// Structure for a word
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

// Function to split a line of text into words
void split_line(char *line, Word words[MAX_WORDS]) {
    char *word = strtok(line, ",.?!;:");
    int i = 0;

    while (word!= NULL && i < MAX_WORDS) {
        strcpy(words[i].word, word);
        words[i].count = 1;
        i++;
        word = strtok(NULL, ",.?!;:");
    }
}

// Function to print the frequency of each word
void print_frequency(Word words[MAX_WORDS]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

// Function to compare two words (ignoring case)
int compare_words(const void *a, const void *b) {
    Word *word1 = (Word *)a;
    Word *word2 = (Word *)b;

    return strcasecmp(word1->word, word2->word);
}

// Function to sort the words by frequency
void sort_words(Word words[MAX_WORDS]) {
    qsort(words, MAX_WORDS, sizeof(Word), compare_words);
}

int main() {
    FILE *file;
    char line[1000];
    Word words[MAX_WORDS];

    // Open the file for reading
    file = fopen("romeo_and_juliet.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Split the line into words
        split_line(line, words);

        // Sort the words by frequency
        sort_words(words);

        // Print the frequency of each word
        printf("Frequency of words in line '%s':\n", line);
        print_frequency(words);
        printf("\n");
    }

    // Close the file
    fclose(file);

    return 0;
}