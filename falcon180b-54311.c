//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000 // Maximum number of words to count
#define WORD_LENGTH 100 // Maximum length of a word

typedef struct {
    char word[WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[WORD_LENGTH];
    char word[WORD_LENGTH];
    int wordCount = 0;
    WordCount words[MAX_WORDS];

    // Open file for reading
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Loop through each line in the file
    while (fgets(line, WORD_LENGTH, file)!= NULL) {
        // Remove newline character from line
        line[strcspn(line, "\n")] = '\0';

        // Loop through each word in the line
        char *token = strtok(line, ",.?!;:\"'");
        while (token!= NULL) {
            // Convert word to lowercase
            strcpy(word, token);
            for (int i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }

            // Check if word is already in the array
            int found = 0;
            for (int i = 0; i < wordCount; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // Add word to the array if it's not already there
            if (!found) {
                strcpy(words[wordCount].word, word);
                words[wordCount].count = 1;
                wordCount++;
            }

            token = strtok(NULL, ",.?!;:\"'");
        }
    }

    // Close file
    fclose(file);

    // Sort array by word count
    for (int i = 0; i < wordCount - 1; i++) {
        for (int j = i + 1; j < wordCount; j++) {
            if (words[j].count > words[i].count) {
                WordCount temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print word count results
    printf("Word Count Results:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}