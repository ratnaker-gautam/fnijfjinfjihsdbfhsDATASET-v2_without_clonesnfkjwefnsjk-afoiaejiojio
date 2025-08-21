//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[100];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    int uniqueWordCount = 0;
    WordFrequency words[MAX_WORDS];

    // Open the file for reading
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *p = strtok(line, ",.!?;:");
        while (p!= NULL) {
            // Convert the word to lowercase and remove punctuation
            char *q = p;
            while (*q!= '\0') {
                if (!isalnum(*q)) {
                    *q = '\0';
                    break;
                }
                q++;
            }

            // Check if the word is already in the words array
            int i;
            for (i = 0; i < uniqueWordCount; i++) {
                if (strcmp(words[i].word, p) == 0) {
                    break;
                }
            }

            // If the word is not in the words array, add it
            if (i == uniqueWordCount) {
                strcpy(words[uniqueWordCount].word, p);
                words[uniqueWordCount].frequency = 1;
                uniqueWordCount++;
            } else {
                words[i].frequency++;
            }

            p = strtok(NULL, ",.!?;:");
        }
        wordCount += 1;
    }

    // Sort the words array by frequency
    qsort(words, uniqueWordCount, sizeof(WordFrequency), compareWords);

    // Print the word frequency count
    printf("Word\tFrequency\n");
    for (int i = 0; i < uniqueWordCount; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }

    // Print the total word count
    printf("\nTotal words: %d\n", wordCount);

    return 0;
}