//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int count;
} Word;

Word dictionary[MAX_WORDS];
int dictionary_size;

int compare_words(const void *a, const void *b) {
    Word *word1 = (Word *)a;
    Word *word2 = (Word *)b;
    return strcmp(word1->word, word2->word);
}

void load_dictionary() {
    FILE *fp = fopen("dictionary.txt", "r");
    if (fp == NULL) {
        perror("Error opening dictionary file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_WORD_LENGTH + 1];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        // Convert word to lowercase
        for (int i = 0; line[i] != '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        // Add word to dictionary
        strcpy(dictionary[dictionary_size].word, line);
        dictionary[dictionary_size].count = 0;
        dictionary_size++;
    }

    fclose(fp);
}

int main() {
    // Load dictionary
    load_dictionary();

    // Get text from user
    char text[1000];
    printf("Enter text to check for spelling errors: ");
    fgets(text, sizeof(text), stdin);

    // Remove punctuation and convert text to lowercase
    for (int i = 0; text[i] != '\0'; i++) {
        if (ispunct(text[i])) {
            text[i] = ' ';
        }
        text[i] = tolower(text[i]);
    }

    // Split text into words
    char *words[100];
    int num_words = 0;
    char *word = strtok(text, " ");
    while (word != NULL) {
        words[num_words++] = word;
        word = strtok(NULL, " ");
    }

    // Check spelling of each word
    for (int i = 0; i < num_words; i++) {
        // Perform binary search on dictionary
        int low = 0;
        int high = dictionary_size - 1;
        while (low <= high) {
            int mid = (low + high) / 2;
            int cmp = strcmp(words[i], dictionary[mid].word);
            if (cmp == 0) {
                dictionary[mid].count++;
                break;
            } else if (cmp < 0) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }

        // If word not found in dictionary, print error message
        if (low > high) {
            printf("%s is not a valid word.\n", words[i]);
        }
    }

    // Print words with spelling errors
    for (int i = 0; i < dictionary_size; i++) {
        if (dictionary[i].count == 0) {
            printf("%s was not found in the text.\n", dictionary[i].word);
        }
    }

    return 0;
}