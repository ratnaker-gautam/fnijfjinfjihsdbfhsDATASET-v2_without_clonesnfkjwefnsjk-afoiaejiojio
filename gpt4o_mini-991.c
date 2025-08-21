//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to clean a word by removing punctuations and converting to lowercase
void clean_word(char *word) {
    int j = 0;
    for(int i = 0; word[i]; i++) {
        if(isalnum(word[i])) {
            word[j++] = tolower(word[i]);
        }
    }
    word[j] = '\0';
}

// Structure to hold a word and its frequency
typedef struct {
    char *word;
    int count;
} WordFrequency;

// Function to compare two WordFrequency structs for qsort
int compare(const void *a, const void *b) {
    WordFrequency *wf1 = (WordFrequency *)a;
    WordFrequency *wf2 = (WordFrequency *)b;
    return wf2->count - wf1->count;  // Sort by freq in descending order
}

// Main function to read input text, count word frequencies and display them
int main() {
    char *text = NULL;
    size_t len = 0;
    ssize_t read;

    // Read the input from stdin
    printf("Enter your text (Ctrl+D to end):\n");
    while ((read = getline(&text, &len, stdin)) != -1) {
        // Process the input line
        char *word = strtok(text, " \n\t,.!?:;\"'-");
        WordFrequency *wordArray = malloc(sizeof(WordFrequency) * 1000);
        int uniqueWords = 0;

        while (word != NULL) {
            clean_word(word);
            int found = 0;

            // Search if word already exists in the array
            for (int i = 0; i < uniqueWords; i++) {
                if (strcmp(wordArray[i].word, word) == 0) {
                    wordArray[i].count++;
                    found = 1;
                    break;
                }
            }

            // If not found, add it as a new word
            if (!found && uniqueWords < 1000) {
                wordArray[uniqueWords].word = strdup(word);
                wordArray[uniqueWords].count = 1;
                uniqueWords++;
            }

            word = strtok(NULL, " \n\t,.!?:;\"'-");
        }

        // Sort the words by frequency
        qsort(wordArray, uniqueWords, sizeof(WordFrequency), compare);

        // Print the frequency of words
        printf("\nWord Frequencies:\n");
        for (int i = 0; i < uniqueWords; i++) {
            printf("%s: %d\n", wordArray[i].word, wordArray[i].count);
            free(wordArray[i].word);  // Free the duplicated word
        }

        free(wordArray); // free the word frequency array
    }

    free(text); // free the input string

    return 0;
}