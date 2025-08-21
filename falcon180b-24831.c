//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: accurate
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int num_words = 0;

    // Open the file
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int i = 0;
        char *word = strtok(line, " \n\t\r\f\v");
        while (word!= NULL && i < MAX_WORDS) {
            // Convert the word to lowercase
            for (int j = 0; j < strlen(word); j++) {
                word[j] = tolower(word[j]);
            }
            // Check if the word is already in the array of words
            int found = 0;
            for (int k = 0; k < num_words; k++) {
                if (strcmp(words[k].word, word) == 0) {
                    found = 1;
                    words[k].count++;
                    break;
                }
            }
            // If the word is not found, add it to the array
            if (!found) {
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
            i++;
            word = strtok(NULL, " \n\t\r\f\v");
        }
    }

    // Print the word count
    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close the file
    fclose(file);

    return 0;
}