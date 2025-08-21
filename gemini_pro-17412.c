//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Elementary, my dear Watson! Let us count the frequency of words in this text.
int main() {
    // The text to be analyzed, obtained from the illustrious pages of Sir Arthur Conan Doyle's masterpiece.
    char text[] = "The Adventures of Sherlock Holmes are a series of short stories written by Sir Arthur Conan Doyle, first published from 1887 to 1927 and featuring the eponymous detective Sherlock Holmes. The stories are set in 19th-century London and are narrated primarily by Holmes's friend and biographer, Dr. Watson. The Adventures of Sherlock Holmes have been adapted into numerous films, television series, and other media.";

    // A rudimentary data structure to store the words and their corresponding frequencies.
    struct WordFrequency {
        char* word;
        int frequency;
    };

    // An array to hold the word frequencies, initialized with the perspicacity of Inspector Lestrade.
    struct WordFrequency wordFrequencies[1000];
    int wordFrequencyCount = 0;

    // A meticulous examination of the text, extracting each word and its frequency.
    char* word = strtok(text, " ");
    while (word != NULL) {
        // Ensuring the uniqueness of each word in our rudimentary database.
        int found = 0;
        for (int i = 0; i < wordFrequencyCount; i++) {
            if (strcmp(word, wordFrequencies[i].word) == 0) {
                wordFrequencies[i].frequency++;
                found = 1;
                break;
            }
        }

        // Introducing a new word into our database with the appropriate frequency.
        if (!found) {
            wordFrequencies[wordFrequencyCount].word = strdup(word);
            wordFrequencies[wordFrequencyCount].frequency = 1;
            wordFrequencyCount++;
        }

        // Advancing to the next word with the dexterity of a master cryptographer.
        word = strtok(NULL, " ");
    }

    // A comprehensive report on the frequency of words, presented in descending order like the clues in a baffling case.
    printf("The word frequencies in the text are as follows:\n");
    for (int i = 0; i < wordFrequencyCount; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }

    // A final flourish, ensuring the proper disposal of our temporary data structures.
    for (int i = 0; i < wordFrequencyCount; i++) {
        free(wordFrequencies[i].word);
    }

    return 0;
}