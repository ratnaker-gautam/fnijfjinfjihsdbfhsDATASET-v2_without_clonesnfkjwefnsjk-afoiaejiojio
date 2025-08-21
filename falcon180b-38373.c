//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 5000
#define MAX_WORD_LENGTH 50

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int i, j, k, word_count = 0;
    struct word words[MAX_WORDS];

    // Open file for reading
    file = fopen("post-apocalyptic.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    // Read file into memory
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        i = 0;
        while (line[i]!= '\0') {
            if (isalpha(line[i])) {
                j = 0;
                while (isalpha(line[i]) && j < MAX_WORD_LENGTH - 1) {
                    word[j] = line[i];
                    i++;
                    j++;
                }
                word[j] = '\0';

                // Check if word is already in the array
                for (k = 0; k < word_count; k++) {
                    if (strcmp(words[k].word, word) == 0) {
                        // Word is already in the array, increment count
                        words[k].count++;
                        break;
                    }
                }

                // Word is not in the array, add it
                if (k == word_count) {
                    strcpy(words[word_count].word, word);
                    words[word_count].count = 1;
                    word_count++;
                }
            }
            i++;
        }
    }

    fclose(file);

    // Print word count
    printf("Word count:\n");
    for (i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}