//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    int i, j;
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    // Open the file
    file = fopen("spam.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Convert line to lowercase
        for (i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line into words
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            // Check if word is already in the word count array
            for (j = 0; j < num_words; j++) {
                if (strcmp(words[j].word, token) == 0) {
                    words[j].count++;
                    break;
                }
            }

            // If word is not in the array, add it
            if (j == num_words) {
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }

            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    // Close the file
    fclose(file);

    // Print the word count for each word
    printf("Word count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}