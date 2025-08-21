//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100
#define EBOOK_FILE "ebook.txt"

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    FILE *ebook;
    char line[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open the ebook file
    ebook = fopen(EBOOK_FILE, "r");
    if (ebook == NULL) {
        printf("Error opening ebook file.\n");
        return 1;
    }

    // Read the ebook line by line
    while (fgets(line, MAX_WORD_LENGTH, ebook)!= NULL) {
        // Convert all characters to lowercase
        for (i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Count the frequency of each word
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int j;
            for (j = 0; j < numWords; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    words[j].count++;
                    break;
                }
            }
            if (j == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Too many words in ebook.\n");
                    fclose(ebook);
                    return 1;
                }
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    // Close the ebook file
    fclose(ebook);

    // Print the word frequency table
    printf("Word frequency table:\n");
    for (i = 0; i < numWords; i++) {
        printf("%-20s %d\n", words[i].word, words[i].count);
    }

    return 0;
}