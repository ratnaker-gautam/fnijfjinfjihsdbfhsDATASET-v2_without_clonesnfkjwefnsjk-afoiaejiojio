//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

// Function to count the number of words in a string
int countWords(char *str) {
    int count = 0;
    char *word = strtok(str, ",.!?;:");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, ",.!?;:");
    }
    return count;
}

// Function to print the top N most frequent words
void printTopWords(char *filename, int numWords) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    int wordCounts[MAX_NUM_WORDS] = {0};
    char topWords[MAX_NUM_WORDS][MAX_WORD_LENGTH] = {""};

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    // Count the frequency of each word
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, topWords[i]) == 0) {
                    wordCounts[i]++;
                    break;
                }
            }
            if (i == numWords) {
                strcpy(topWords[i], word);
                wordCounts[i] = 1;
            }
            word = strtok(NULL, ",.!?;:");
        }
    }

    // Print the top N most frequent words
    printf("Top %d most frequent words:\n", numWords);
    for (int i = 0; i < numWords; i++) {
        if (wordCounts[i] > 0) {
            printf("%s: %d\n", topWords[i], wordCounts[i]);
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <filename> <num_words>\n", argv[0]);
        exit(1);
    }

    int numWords = atoi(argv[2]);
    if (numWords <= 0 || numWords > MAX_NUM_WORDS) {
        printf("Error: invalid number of words\n");
        exit(1);
    }

    char *filename = argv[1];
    int numLines = countWords(filename);
    int wordsPerLine = numLines / numWords;

    if (numLines % numWords!= 0) {
        wordsPerLine++;
    }

    printTopWords(filename, numWords);

    return 0;
}