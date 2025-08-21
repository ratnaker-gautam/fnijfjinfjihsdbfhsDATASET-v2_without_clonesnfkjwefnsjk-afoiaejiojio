//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1024];
    char *word;
    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;
    int i;

    // Open the input file
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file '%s'.\n", argv[1]);
        return 1;
    }

    // Read the input file and count the words
    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.!?;:\"'`[]{}()");
        while (word!= NULL) {
            // Convert the word to lowercase
            for (i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }

            // Check if the word is already in the word_counts array
            int found = 0;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    word_counts[i].count++;
                    found = 1;
                    break;
                }
            }

            // If the word is not found, add it to the array (if there is space)
            if (!found && num_words < MAX_WORDS) {
                strncpy(word_counts[num_words].word, word, MAX_WORD_LENGTH);
                word_counts[num_words].count = 1;
                num_words++;
            }

            word = strtok(NULL, ",.!?;:\"'`[]{}()");
        }
    }

    // Print the word counts
    printf("Word\tCount\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    // Close the input file
    fclose(file);

    return 0;
}