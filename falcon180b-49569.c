//Falcon-180B DATASET v1.0 Category: Educational ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    char input[MAX_WORD_LENGTH];
    char *word;
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;
    int i;

    // Seed the random number generator
    srand(time(NULL));

    // Initialize the word counts to zero
    for (i = 0; i < MAX_WORDS; i++) {
        word_counts[i].count = 0;
    }

    // Read in words from standard input until the user is done
    printf("Enter words to count (enter 'done' when finished):\n");
    while (num_words < MAX_WORDS && fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        word = strtok(input, " \n\r\t");
        while (word!= NULL) {
            // Convert the word to lowercase
            for (i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }

            // Look up the word in the word_counts array
            int index = rand() % MAX_WORDS;
            while (index < num_words && strcmp(word, word_counts[index].word)!= 0) {
                index = (index + 1) % MAX_WORDS;
            }

            // Increment the word count
            word_counts[index].count++;

            // Move on to the next word
            word = strtok(NULL, " \n\r\t");
        }
        num_words++;
    }

    // Print out the word counts
    printf("Word counts:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}