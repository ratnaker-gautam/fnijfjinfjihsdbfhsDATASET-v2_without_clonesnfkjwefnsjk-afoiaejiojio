//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *word;
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;
    int i;

    // Open the file for reading
    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        // Convert the line to lowercase
        for (i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line into words
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            // Check if we've reached the maximum number of words
            if (num_words == MAX_WORDS) {
                printf("Error: too many words.\n");
                exit(1);
            }

            // Add the word to the list of word counts
            strcpy(word_counts[num_words].word, word);
            word_counts[num_words].count = 1;
            num_words++;

            // Get the next word
            word = strtok(NULL, ",.?!;:");
        }
    }

    // Print the word counts
    printf("Word Counts:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    // Close the file
    fclose(file);

    return 0;
}