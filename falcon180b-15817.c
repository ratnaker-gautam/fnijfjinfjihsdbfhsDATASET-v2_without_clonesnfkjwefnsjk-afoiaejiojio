//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: lively
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[100];
    char word[MAX_WORD_LENGTH];
    int i, j, k, word_count = 0;
    WordCount words[MAX_WORDS];

    // Open file for reading
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read file and count words
    while (fgets(line, 100, file)!= NULL) {
        i = 0;
        while (i < strlen(line)) {
            j = 0;
            while (j < strlen(line) &&!isspace(line[j])) {
                word[j] = tolower(line[j]);
                j++;
            }
            word[j] = '\0';

            // Check if word is already in hash table
            for (k = 0; k < word_count; k++) {
                if (strcmp(words[k].word, word) == 0) {
                    words[k].count++;
                    break;
                }
            }

            // If word is not in hash table, add it
            if (k == word_count) {
                strcpy(words[word_count].word, word);
                words[word_count].count = 1;
                word_count++;
            }

            i += j;
        }
    }

    // Close file
    fclose(file);

    // Print word count and frequency
    printf("Word\tFrequency\n");
    for (i = 0; i < word_count; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}