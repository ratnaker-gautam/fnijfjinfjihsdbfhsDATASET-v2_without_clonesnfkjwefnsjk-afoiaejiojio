//Falcon-180B DATASET v1.0 Category: Text processing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    struct word_count words[MAX_WORDS];
    int num_words = 0;
    int i;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read each line from the input file and tokenize it into words
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Check if we have reached the maximum number of words
            if (num_words == MAX_WORDS) {
                printf("Warning: Maximum number of words (%d) reached.\n", MAX_WORDS);
                break;
            }

            // Copy the word to a struct and increment its count
            strcpy(words[num_words].word, token);
            words[num_words].count++;
            num_words++;

            // Get the next token
            token = strtok(NULL, ",.?!;:");
        }
    }

    // Sort the words by their frequency in descending order
    for (i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (words[i].count < words[j].count) {
                struct word_count temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print the sorted list of words and their frequencies
    printf("Word\tFrequency\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    // Close the input file
    fclose(file);

    return 0;
}