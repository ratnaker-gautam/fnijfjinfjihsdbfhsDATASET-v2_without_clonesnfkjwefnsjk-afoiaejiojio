//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define MAX_LINE_LENGTH 1000

// Structure to store word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFreq;

// Function to compare two words (case insensitive)
int compareWords(const void *a, const void *b) {
    const WordFreq *word1 = (const WordFreq *)a;
    const WordFreq *word2 = (const WordFreq *)b;
    return strcasecmp(word1->word, word2->word);
}

// Function to convert a string to lowercase
void strtolower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to trim line breaks and whitespace
void trimNewline(char *str) {
    char *newline = strchr(str, '\n');
    if (newline) {
        *newline = '\0';
    }
}

// Function to perform word frequency count
int wordFrequencyCounter(WordFreq *words, const char *text) {
    char *word;
    int wordCount = 0;
    
    // Tokenizing the text into words
    char *textCopy = strdup(text);
    word = strtok(textCopy, " ,.!?;:\n\t");
    
    while (word != NULL) {
        strtolower(word);
        
        int found = 0;
        for (int i = 0; i < wordCount; i++) {
            if (strcmp(words[i].word, word) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }

        if (!found && wordCount < MAX_WORDS) {
            strcpy(words[wordCount].word, word);
            words[wordCount].count = 1;
            wordCount++;
        }
        
        word = strtok(NULL, " ,.!?;:\n\t");
    }

    free(textCopy);
    return wordCount;
}

// Function to print the word counts
void printWordCounts(WordFreq *words, int count) {
    printf("\n🎉 Word Frequency Counts 🎉\n");
    printf("==============================\n");
    for (int i = 0; i < count; i++) {
        printf("* %s: %d occurrences\n", words[i].word, words[i].count);
    }
    printf("==============================\n");
}

int main() {
    printf("🌈 Welcome to the Cheerful Word Frequency Counter! 🌈\n");
    printf("Please enter your text (Ctrl+D to end input):\n");

    char line[MAX_LINE_LENGTH];
    char text[MAX_LINE_LENGTH * 100] = "";
    
    // Read multiple lines of input until EOF (Ctrl+D)
    while (fgets(line, sizeof(line), stdin)) {
        trimNewline(line);
        strcat(text, line);
        strcat(text, " "); // Add a space between lines
    }

    // Create an array to hold word frequency data
    WordFreq words[MAX_WORDS];
    
    // Count the words
    int wordCount = wordFrequencyCounter(words, text);
    
    // Sort the words alphabetically
    qsort(words, wordCount, sizeof(WordFreq), compareWords);
    
    // Print results
    printWordCounts(words, wordCount);

    printf("\nThank you for using the Cheerful Word Frequency Counter! 🎈\n");
    return 0;
}