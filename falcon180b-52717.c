//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    return strcmp(wordA->word, wordB->word);
}

void countWords(char *text) {
    int wordCount = 0;
    int maxWordLength = 0;
    char *word = NULL;
    int wordLength = 0;
    WordCount words[MAX_WORDS];

    // Initialize all word counts to 0
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    // Process each character in the text
    for (int i = 0; text[i]!= '\0'; i++) {
        if (isalpha(text[i])) {
            // Start of a new word
            word = &text[i];
            wordLength = 1;
        } else if (word!= NULL) {
            // End of a word
            word[wordLength] = '\0';
            wordCount++;

            if (wordLength > maxWordLength) {
                maxWordLength = wordLength;
            }

            // Update the word count in the hash table
            int index = hash(word) % MAX_WORDS;
            while (words[index].word!= NULL && strcmp(words[index].word, word)!= 0) {
                index = (index + 1) % MAX_WORDS;
            }
            words[index].count++;

            word = NULL;
            wordLength = 0;
        }
    }

    // Process the last word
    if (word!= NULL) {
        word[wordLength] = '\0';
        wordCount++;

        if (wordLength > maxWordLength) {
            maxWordLength = wordLength;
        }

        // Update the word count in the hash table
        int index = hash(word) % MAX_WORDS;
        while (words[index].word!= NULL && strcmp(words[index].word, word)!= 0) {
            index = (index + 1) % MAX_WORDS;
        }
        words[index].count++;

        word = NULL;
        wordLength = 0;
    }

    // Sort the words by frequency
    qsort(words, wordCount, sizeof(WordCount), compareWords);

    // Print the word count summary
    printf("Total words: %d\n", wordCount);
    printf("Unique words: %d\n", MAX_WORDS - wordCount);
    printf("Average word length: %.2f\n", (float)strlen(text) / wordCount);
    printf("Longest word length: %d\n", maxWordLength);

    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int hash(char *word) {
    int hash = 0;
    while (*word) {
        hash = (hash * 31 + *word++) % MAX_WORDS;
    }
    return hash;
}

int main() {
    char text[1000000];
    printf("Enter the text to count words:\n");
    fgets(text, sizeof(text), stdin);
    countWords(text);

    return 0;
}