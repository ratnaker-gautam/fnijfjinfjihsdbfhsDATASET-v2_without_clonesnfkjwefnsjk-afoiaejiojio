//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char input[MAX_WORD_LENGTH];
    char *word;
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;
    int i;

    // Check that the user provided a file argument
    if (argc < 2) {
        printf("Please provide a file argument.\n");
        return 1;
    }

    // Open the file for reading
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    // Read the file line by line
    while (fgets(input, MAX_WORD_LENGTH, file)!= NULL) {
        // Convert the line to lowercase
        for (i = 0; input[i]!= '\0'; i++) {
            input[i] = tolower(input[i]);
        }

        // Tokenize the line into words
        word = strtok(input, " \t\n\r\f\v,.?!;:");
        while (word!= NULL && num_words < MAX_WORDS) {
            // Check if the word is already in the word_counts array
            for (i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    // If the word is already in the array, increment its count
                    word_counts[i].count++;
                    break;
                }
            }
            // If the word is not in the array, add it and set its count to 1
            if (i == num_words) {
                strcpy(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            }
            // Get the next word
            word = strtok(NULL, " \t\n\r\f\v,.?!;:");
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