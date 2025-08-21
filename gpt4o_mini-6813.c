//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

// A struct to store words and their counts
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Function to compare two words (for sorting)
int compare(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;
    return strcmp(wordA->word, wordB->word);
}

// Function to add or update word count
void add_word(WordCount words[], int *total_words, const char *word) {
    for (int i = 0; i < *total_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    // Add new word
    strncpy(words[*total_words].word, word, MAX_WORD_LENGTH - 1);
    words[*total_words].word[MAX_WORD_LENGTH - 1] = '\0'; // Ensure null-termination
    words[*total_words].count = 1;
    (*total_words)++;
}

// Function to print the word count
void print_word_count(WordCount words[], int total_words) {
    printf("\nWord Count Summary:\n");
    for (int i = 0; i < total_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE *file;
    char filename[100];
    char line[1024];
    WordCount words[MAX_WORDS] = {0};
    int total_words = 0;

    printf("Welcome to the C Word Count Tool!\n");
    printf("A heartfelt thank you for using this program.\n");
    
    // Input a file name
    printf("Please enter the name of the file to analyze: ");
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = 0; // Remove the newline character

    // Open the file
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Could not open file: %s\n", filename);
        return EXIT_FAILURE;
    }

    // Read lines and count words
    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            add_word(words, &total_words, token);
            token = strtok(NULL, " \t\n");
        }
    }

    // Close the file
    fclose(file);
    
    // Sort and print the words
    qsort(words, total_words, sizeof(WordCount), compare);
    print_word_count(words, total_words);

    printf("\nThank you for using the C Word Count Tool. We hope you found it useful!\n");
    return EXIT_SUCCESS;
}