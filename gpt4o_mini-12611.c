//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LETTER_LENGTH 1024
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

// Structure to hold word frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFreq;

// Function prototypes
void analyzeLetters(const char *fileName);
void displayTopWords(WordFreq *wordFreq, int count);
int compare(const void *a, const void *b);

int main() {
    printf("Welcome to the Log of Love Letters!\n");
    printf("Let's discover the words that echo the sentiments of the heart...\n");

    const char *fileName = "love_letters.log";
    analyzeLetters(fileName);

    return 0;
}

void analyzeLetters(const char *fileName) {
    FILE *file = fopen(fileName, "r");
    if (!file) {
        printf("Alas! The letters of love could not be found.\n");
        return;
    }

    char line[MAX_LETTER_LENGTH];
    WordFreq wordFreq[MAX_WORDS];
    int distinctWords = 0;

    // Affectionate words to track
    const char *affectionateWords[] = {
        "love", "darling", "sweetheart", "kiss", "beloved",
        "hearts", "passion", "adoration", "romance", "tender",
        "cherish", "intimacy", "devotion", "affection", "desire"
    };
    const int wordCount = sizeof(affectionateWords) / sizeof(affectionateWords[0]);

    // Initialize the wordFreq array
    for (int i = 0; i < wordCount; i++) {
        strcpy(wordFreq[i].word, affectionateWords[i]);
        wordFreq[i].frequency = 0;
    }

    // Read each line and count affectionate words
    while (fgets(line, sizeof(line), file)) {
        for (int i = 0; i < wordCount; i++) {
            char *pos = strstr(line, affectionateWords[i]);
            while (pos) {
                wordFreq[i].frequency++;
                pos = strstr(pos + 1, affectionateWords[i]);
            }
        }
    }

    fclose(file);

    // Displaying results
    printf("\nThe Echoes of Love:\n");
    for (int i = 0; i < wordCount; i++) {
        if (wordFreq[i].frequency > 0) {
            printf("%s: %d times\n", wordFreq[i].word, wordFreq[i].frequency);
        }
    }

    // Sorting and displaying top affectionate words
    printf("\nThe Most Popular Love Words:\n");
    qsort(wordFreq, wordCount, sizeof(WordFreq), compare);
    displayTopWords(wordFreq, wordCount);

    printf("\nMay love's melody forever sing in your heart!\n");
}

int compare(const void *a, const void *b) {
    WordFreq *wordA = (WordFreq *)a;
    WordFreq *wordB = (WordFreq *)b;
    return wordB->frequency - wordA->frequency;  // Descending order
}

void displayTopWords(WordFreq *wordFreq, int count) {
    for (int i = 0; i < count && wordFreq[i].frequency > 0; i++) {
        printf("%d. %s - %d times\n", i + 1, wordFreq[i].word, wordFreq[i].frequency);
    }
}