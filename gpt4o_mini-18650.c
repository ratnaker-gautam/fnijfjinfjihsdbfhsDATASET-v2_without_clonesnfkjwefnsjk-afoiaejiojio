//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_WORDS 1000

// Structure to hold the word and its frequency
typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFreq;

// Function prototypes
void addWord(WordFreq *words, int *numWords, char *word);
void toLowerCase(char *str);
int compare(const void *a, const void *b);

int main() {
    WordFreq words[MAX_WORDS];
    int numWords = 0;
    char inputLine[1000];

    printf("Welcome to the C Word Frequency Counter!\n");
    printf("Enter a line of text (type END to finish):\n");

    // Read lines until "END" is encountered
    while (1) {
        fgets(inputLine, sizeof(inputLine), stdin);

        // Break if user enters "END"
        if (strncmp(inputLine, "END", 3) == 0) {
            break;
        }

        // Split the line into words
        char *word = strtok(inputLine, " \n\t");
        while (word != NULL) {
            toLowerCase(word);
            addWord(words, &numWords, word);
            word = strtok(NULL, " \n\t");
        }
    }

    // Sort the words by frequency
    qsort(words, numWords, sizeof(WordFreq), compare);

    // Display the results
    printf("\nWord Frequencies:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to add words to the frequency array
void addWord(WordFreq *words, int *numWords, char *word) {
    for (int i = 0; i < *numWords; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }

    // If the word is new, add it to the array
    if (*numWords < MAX_WORDS) {
        strcpy(words[*numWords].word, word);
        words[*numWords].count = 1;
        (*numWords)++;
    } else {
        printf("Warning: Maximum word count reached. '%s' was not added.\n", word);
    }
}

// Function to compare two WordFreq structures for sorting
int compare(const void *a, const void *b) {
    WordFreq *wordA = (WordFreq *)a;
    WordFreq *wordB = (WordFreq *)b;

    // Compare by count first; if equal, compare by word alphabetically
    if (wordB->count != wordA->count) {
        return wordB->count - wordA->count; // Sort by count descending
    } else {
        return strcmp(wordA->word, wordB->word); // Sort by word ascending
    }
}