//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_WORDS 10000

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int num_words = 0;
    int i;

    // Check if the user provided a filename as an argument
    if (argc < 2) {
        printf("Error: Please provide a filename as an argument.\n");
        return 1;
    }

    // Open the file for reading
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    // Read each line from the file
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        // Convert the line to lowercase
        for (i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Extract each word from the line
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Check if the word is too long
            if (strlen(token) > MAX_WORD_LENGTH) {
                printf("Warning: Skipping word '%s' because it is too long.\n", token);
            } else {
                // Check if the word is already in the list
                int found = 0;
                for (i = 0; i < num_words; i++) {
                    if (strcmp(token, words[i].word) == 0) {
                        words[i].count++;
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    // Add the word to the list
                    if (num_words >= MAX_WORDS) {
                        printf("Warning: Reached maximum number of words (%d).\n", MAX_WORDS);
                        break;
                    }
                    strcpy(words[num_words].word, token);
                    words[num_words].count = 1;
                    num_words++;
                }
            }
            // Get the next word
            token = strtok(NULL, ",.?!;:");
        }
    }

    // Close the file
    fclose(file);

    // Print the word counts
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}