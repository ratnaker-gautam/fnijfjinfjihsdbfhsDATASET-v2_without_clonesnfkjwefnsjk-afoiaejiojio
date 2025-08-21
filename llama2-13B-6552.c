//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: creative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 20

// Define a struct to hold a word and its frequency
typedef struct {
    char *word;
    int frequency;
} word_t;

// Define an array to store the words and their frequencies
word_t words[MAX_WORDS];

int main() {
    // Read in the text from the user
    char text[MAX_LINE_LENGTH];
    printf("Enter a sentence or paragraph: ");
    fgets(text, MAX_LINE_LENGTH, stdin);

    // Tokenize the text into words
    char *token = strtok(text, " ");
    int i = 0;
    while (token != NULL) {
        words[i].word = token;
        words[i].frequency = 1;
        i++;
        token = strtok(NULL, " ");
    }

    // Print the most common words
    int max_frequency = 0;
    char *max_word = NULL;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].frequency > max_frequency) {
            max_frequency = words[i].frequency;
            max_word = words[i].word;
        }
    }
    printf("The most common word is: %s (%d times)\n", max_word, max_frequency);

    // Print the least common words
    int min_frequency = 1000;
    char *min_word = NULL;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].frequency < min_frequency) {
            min_frequency = words[i].frequency;
            min_word = words[i].word;
        }
    }
    printf("The least common word is: %s (%d times)\n", min_word, min_frequency);

    // Print the words in a rainbow color scheme
    for (int i = 0; i < MAX_WORDS; i++) {
        printf("%s (%d times) ", words[i].word, words[i].frequency);
        if (i % 2 == 0) {
            printf("(\\033[38;5;196m%s\\033[0m) ", words[i].word);
        } else {
            printf("(\\033[38;5;218m%s\\033[0m) ", words[i].word);
        }
    }

    return 0;
}