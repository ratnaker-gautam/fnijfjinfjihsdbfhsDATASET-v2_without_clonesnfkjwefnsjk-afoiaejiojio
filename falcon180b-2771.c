//Falcon-180B DATASET v1.0 Category: Data mining ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    WordCount *wc1 = (WordCount*)a;
    WordCount *wc2 = (WordCount*)b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open the text file for reading
    file = fopen("text.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read each line of the text file
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Convert the line to lowercase
        for (i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Extract each word from the line
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            // Check if the word is already in the array
            int found = 0;
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            // Add the word to the array if it's not already there
            if (!found) {
                strncpy(words[numWords].word, token, MAX_WORD_LENGTH);
                words[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, ",.!?;:");
        }
    }

    // Sort the array of words by frequency
    qsort(words, numWords, sizeof(WordCount), compare);

    // Print the top 10 most frequent words
    printf("Top 10 most frequent words:\n");
    for (i = 0; i < 10 && i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close the text file
    fclose(file);
    return 0;
}