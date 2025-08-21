//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    char *token;
    int num_words = 0;
    WordCount words[MAX_WORDS];

    // Open the file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    // Read the file line by line
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            // Convert to lowercase
            for (int i = 0; i < strlen(token); i++) {
                token[i] = tolower(token[i]);
            }

            // Check if word is already in the array
            int found = 0;
            for (int i = 0; i < num_words; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // If word is not found, add it to the array
            if (!found) {
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }

            token = strtok(NULL, " ");
        }
    }

    // Print the word count
    printf("Word Count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close the file
    fclose(file);

    return 0;
}