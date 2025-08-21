//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: funny
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[1024];
    char *word;
    int i, j, k;
    WordCount words[MAX_WORDS];

    // Initialize all words to zero
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].word = NULL;
        words[i].count = 0;
    }

    // Open file for reading
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    // Read file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Remove newline character at the end of the line
        line[strcspn(line, "\n")] = '\0';

        // Convert line to lowercase
        for (i = 0; line[i]!= '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize line into words
        word = strtok(line, ",.!?;:\"'()[]{}<>");
        while (word!= NULL) {
            // Check if word is already in the array
            for (j = 0; j < i; j++) {
                if (strcmp(word, words[j].word) == 0) {
                    // Word already exists, increment count
                    words[j].count++;
                    break;
                }
            }
            // Word not found, add to array
            if (j == i) {
                if (i < MAX_WORDS) {
                    words[i].word = strdup(word);
                    words[i].count = 1;
                    i++;
                } else {
                    printf("Error: too many unique words.\n");
                    fclose(file);
                    return 1;
                }
            }
            word = strtok(NULL, ",.!?;:\"'()[]{}<>");
        }
    }

    // Print word counts
    printf("Word\tCount\n");
    for (k = 0; k < i; k++) {
        printf("%s\t%d\n", words[k].word, words[k].count);
    }

    // Close file
    fclose(file);

    return 0;
}