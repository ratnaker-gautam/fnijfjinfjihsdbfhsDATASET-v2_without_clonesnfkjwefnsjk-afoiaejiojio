//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of words in a sentence
#define MAX_WORDS 100

// Define the maximum length of a word
#define MAX_WORD_LENGTH 20

// Define the structure of a word
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

// Define the structure of a sentence
typedef struct {
    Word words[MAX_WORDS];
    int num_words;
} Sentence;

// Function to read a sentence from the user
Sentence read_sentence() {
    Sentence sentence;
    sentence.num_words = 0;

    // Read the sentence from the user
    printf("Enter a sentence: ");
    gets(sentence.words[sentence.num_words].word);

    // Tokenize the sentence into words
    while (sentence.words[sentence.num_words].word[0] != '\0') {
        // Increment the number of words in the sentence
        sentence.num_words++;

        // Read the next word from the sentence
        gets(sentence.words[sentence.num_words].word);
    }

    // Return the sentence
    return sentence;
}

// Function to count the number of occurrences of each word in a sentence
void count_words(Sentence sentence) {
    // Initialize the word count array
    int word_count[MAX_WORDS];
    for (int i = 0; i < MAX_WORDS; i++) {
        word_count[i] = 0;
    }

    // Count the number of occurrences of each word in the sentence
    for (int i = 0; i < sentence.num_words; i++) {
        // Get the word
        char *word = sentence.words[i].word;

        // Find the index of the word in the word count array
        int index = -1;
        for (int j = 0; j < MAX_WORDS; j++) {
            if (strcmp(word, sentence.words[j].word) == 0) {
                index = j;
                break;
            }
        }

        // If the word is not in the word count array, add it
        if (index == -1) {
            strcpy(sentence.words[sentence.num_words].word, word);
            word_count[sentence.num_words] = 1;
            sentence.num_words++;
        } else {
            // Increment the count of the word
            word_count[index]++;
        }
    }

    // Print the word count
    for (int i = 0; i < sentence.num_words; i++) {
        printf("%s: %d\n", sentence.words[i].word, word_count[i]);
    }
}

// Main function
int main() {
    // Read a sentence from the user
    Sentence sentence = read_sentence();

    // Count the number of occurrences of each word in the sentence
    count_words(sentence);

    return 0;
}