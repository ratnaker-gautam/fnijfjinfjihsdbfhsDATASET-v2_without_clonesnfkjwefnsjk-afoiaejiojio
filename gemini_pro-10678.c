//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A struct to store a word and its count
typedef struct {
    char *word;
    int count;
} WordCount;

// A function to compare two WordCounts
int compareWordCounts(const void *a, const void *b) {
    const WordCount *wa = (const WordCount *)a;
    const WordCount *wb = (const WordCount *)b;
    return wb->count - wa->count;
}

// A function to count the occurrences of words in a string
WordCount *countWords(const char *string) {
    // Split the string into words
    char *words[1000];
    int numWords = 0;
    char *word = strtok((char *)string, " ");
    while (word != NULL) {
        words[numWords++] = word;
        word = strtok(NULL, " ");
    }

    // Count the occurrences of each word
    WordCount *wordCounts = malloc(sizeof(WordCount) * numWords);
    for (int i = 0; i < numWords; i++) {
        wordCounts[i].word = words[i];
        wordCounts[i].count = 0;
        for (int j = 0; j < numWords; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                wordCounts[i].count++;
            }
        }
    }

    // Sort the word counts in descending order of count
    qsort(wordCounts, numWords, sizeof(WordCount), compareWordCounts);

    // Return the word counts
    return wordCounts;
}

// A function to check if a string is spam
int isSpam(const char *string) {
    // Count the occurrences of words in the string
    WordCount *wordCounts = countWords(string);

    // Check if any of the words in the string are common spam words
    for (int i = 0; i < 100; i++) {
        if (strcmp(wordCounts[i].word, "free") == 0 ||
            strcmp(wordCounts[i].word, "money") == 0 ||
            strcmp(wordCounts[i].word, "click") == 0 ||
            strcmp(wordCounts[i].word, "win") == 0) {
            return 1;
        }
    }

    // Check if the string contains any of the following phrases
    const char *phrases[] = {"make money fast", "get rich quick", "free gift", "click here", "win a prize"};
    for (int i = 0; i < 5; i++) {
        if (strstr(string, phrases[i]) != NULL) {
            return 1;
        }
    }

    // If the string does not contain any spam words or phrases, it is not spam
    return 0;
}

// A function to test the spam detection system
void testSpamDetectionSystem() {
    // Create a list of spam and non-spam strings
    char *strings[] = {
        "This is a spam email.",
        "This is not a spam email.",
        "Free money! Click here to win!",
        "Get rich quick with this amazing new system.",
        "This is a legitimate email.",
        "Please ignore this spam email.",
        "Win a free prize! Just click here.",
        "This is a very important email. Please read it carefully.",
        "This is a test email. Please disregard.",
        "This is a spam email. Please report it to the authorities.",
    };

    // Test each string
    for (int i = 0; i < 10; i++) {
        int isSpamResult = isSpam(strings[i]);
        printf("%s is %s spam.\n", strings[i], isSpamResult ? "likely" : "not likely");
    }
}

int main() {
    // Test the spam detection system
    testSpamDetectionSystem();

    return 0;
}