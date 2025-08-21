//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char **argv) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    int line_number = 1;
    WordCount words[MAX_WORDS];
    int num_words = 0;
    int i;

    // Open the file for reading
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    // Read the file line by line
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        num_words = 0;

        // Tokenize the line into words
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            // Convert the word to lowercase
            for (i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }

            // Check if the word is already in the array
            bool found = false;
            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    found = true;
                    break;
                }
            }

            // If the word is not found, add it to the array
            if (!found) {
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }

            word = strtok(NULL, ",.?!;:");
        }

        // Print the line number and word count
        printf("Line %d: %d words\n", line_number, num_words);
        line_number++;
    }

    // Close the file
    fclose(file);

    // Print the word counts
    printf("\nWord Count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}