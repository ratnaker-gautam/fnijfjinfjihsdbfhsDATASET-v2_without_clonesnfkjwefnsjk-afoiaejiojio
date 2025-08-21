//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 100

// Define the maximum number of words to store
#define MAX_NUM_WORDS 100000

// Define the structure for a word
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

// Define the main function
int main(int argc, char *argv[]) {
    // Check if the correct number of arguments are provided
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open the file for reading
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    // Initialize the word count to zero
    int num_words = 0;

    // Initialize the array of words
    Word words[MAX_NUM_WORDS];

    // Read each line of the file
    char line[1000];
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Remove the new line character from the end of the line
        line[strcspn(line, "\n")] = '\0';

        // Split the line into words
        char *word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            // Convert the word to lowercase
            for (int i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }

            // Check if the word is already in the array
            bool found = false;
            for (int i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    found = true;
                    break;
                }
            }

            // If the word is not in the array, add it
            if (!found) {
                if (num_words >= MAX_NUM_WORDS) {
                    printf("Error: maximum number of words reached\n");
                    fclose(file);
                    return 1;
                }
                strncpy(words[num_words].word, word, MAX_WORD_LENGTH);
                words[num_words].count = 1;
                num_words++;
            }

            // Get the next word
            word = strtok(NULL, ",.!?;:");
        }
    }

    // Print the word count
    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close the file
    fclose(file);
    return 0;
}