//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_WORD_LEN 64
#define MAX_WORDS 1024

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main() {
    FILE *ebook;
    char line[MAX_LINE_LEN];
    char *word;
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open the ebook file
    ebook = fopen("ebook.txt", "r");

    // Check if the file was opened successfully
    if (ebook == NULL) {
        printf("Error opening ebook file.\n");
        exit(1);
    }

    // Read each line from the ebook file
    while (fgets(line, MAX_LINE_LEN, ebook)!= NULL) {
        // Convert the line to lowercase
        for (i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line into words
        word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            // Check if the word is already in the word count array
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            // If the word is not in the array, add it
            if (i == numWords) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }

            word = strtok(NULL, ",.!?;:");
        }
    }

    // Print the word count for each word
    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close the ebook file
    fclose(ebook);

    return 0;
}