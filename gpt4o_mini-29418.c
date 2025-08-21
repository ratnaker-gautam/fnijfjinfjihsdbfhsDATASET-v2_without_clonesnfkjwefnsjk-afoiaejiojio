//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

// This structure represents a word and its corresponding frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFreq;

// Function to check if a word exists in the array
int wordExists(WordFreq wordFreqs[], int size, const char *word) {
    for (int i = 0; i < size; i++) {
        if (strcmp(wordFreqs[i].word, word) == 0) {
            return i; // Return the index of the word if found
        }
    }
    return -1; // Not found
}

int main() {
    // (Drumroll please...) Declare the fabulous crew!
    WordFreq wordFreqs[MAX_WORDS];
    int wordCount = 0;

    // (Pause for a dramatic moment) The user's input awaits!
    printf("Welcome to the Ultimate Word Count Party!\n");
    printf("After I finish counting, I will announce the most popular words that graced our presence today!\n");
    printf("Type away, my dear wordsmith (hit Ctrl+D when done for the most dramatic exit):\n");

    // Let's start gathering the magnificent words
    char input[1024];
    while (fgets(input, sizeof(input), stdin)) {
        // Time for the word party! Let's tokenize the input
        char *token = strtok(input, " \n");
        while (token != NULL) {
            // Check if the party is full
            if (wordCount < MAX_WORDS) {
                int index = wordExists(wordFreqs, wordCount, token);
                if (index != -1) {
                    // The word is back for another round! Let's cheers it again!
                    wordFreqs[index].count++;
                } else {
                    // A new word has arrived! Let's welcome it to our list!
                    strcpy(wordFreqs[wordCount].word, token);
                    wordFreqs[wordCount].count = 1;
                    wordCount++;
                }
            } else {
                printf("Sorry! The word party is FULL! We've reached our limit!\n");
                break;
            }
            token = strtok(NULL, " \n"); // Let's grab the next word!
        }
    }

    // Time to announce the word frequency winners!
    printf("\n🥳 Drumroll...🥁 Here are the word frequencies that vibed with us today! 🎉\n");
    for (int i = 0; i < wordCount; i++) {
        printf("Word: '%s' appeared %d time(s) 🎈\n", wordFreqs[i].word, wordFreqs[i].count);
    }

    // Now it's time to find the coolest word of the party!
    int maxCount = 0;
    char coolestWord[MAX_WORD_LENGTH] = "";
    for (int i = 0; i < wordCount; i++) {
        if (wordFreqs[i].count > maxCount) {
            maxCount = wordFreqs[i].count;
            strcpy(coolestWord, wordFreqs[i].word);
        }
    }

    // The grand finale announcement!
    if (maxCount > 0) {
        printf("\n🌟 And the coolest word of the night is... '%s' with %d appearances! 🌟\n", coolestWord, maxCount);
    } else {
        printf("Looks like no words were brave enough to join our party! 😢\n");
    }

    return 0;
}