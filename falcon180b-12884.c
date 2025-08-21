//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wc1 = a;
    const WordCount* wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE* file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    char* token;
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open the log file
    file = fopen("romeo_and_juliet.log", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read each line of the log file
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Convert line to lowercase
        for (i = 0; line[i]!= '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Check if word is already in the array
            int found = 0;
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            // Add new word to the array
            if (!found) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: too many words.\n");
                    exit(1);
                }
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    // Close the log file
    fclose(file);

    // Sort the words by count
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print the word count
    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}