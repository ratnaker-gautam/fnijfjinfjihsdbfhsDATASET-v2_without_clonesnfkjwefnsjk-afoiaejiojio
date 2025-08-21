//Falcon-180B DATASET v1.0 Category: Text processing ; Style: imaginative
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

int main() {
    FILE *file;
    char line[1000];
    char *token;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    // Open file for reading
    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    // Read file and count words
    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Convert word to lowercase
            char *word = strdup(token);
            for (int i = 0; i < strlen(word); i++) {
                if (isalpha(word[i])) {
                    word[i] = tolower(word[i]);
                }
            }

            // Check if word is already in array
            int found = 0;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // Add word to array if not found
            if (!found) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }

            free(word);
            token = strtok(NULL, ",.?!;:");
        }
    }

    // Close file
    fclose(file);

    // Sort words by frequency
    int swapped;
    do {
        swapped = 0;
        for (int i = 0; i < numWords - 1; i++) {
            if (words[i].count < words[i + 1].count) {
                WordCount temp = words[i];
                words[i] = words[i + 1];
                words[i + 1] = temp;
                swapped = 1;
            }
        }
    } while (swapped);

    // Print word count
    printf("Word Count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}