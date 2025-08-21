//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int main() {
    FILE *file;
    char line[100];
    char word[MAX_WORD_LENGTH];
    int i, j, k;
    int word_count = 0;
    Word words[MAX_WORDS];

    // Open the input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file\n");
        exit(1);
    }

    // Read the words from the input file
    while (fgets(line, 100, file)!= NULL) {
        i = 0;
        while (line[i]!= '\n') {
            if (isalpha(line[i])) {
                j = 0;
                while (isalpha(line[i])) {
                    word[j] = tolower(line[i]);
                    i++;
                    j++;
                }
                word[j] = '\0';
                for (k = 0; k < word_count; k++) {
                    if (strcmp(words[k].word, word) == 0) {
                        words[k].count++;
                        break;
                    }
                }
                if (k == word_count) {
                    words[word_count].word[0] = word[0];
                    words[word_count].count = 1;
                    word_count++;
                }
            }
            i++;
        }
    }

    // Close the input file
    fclose(file);

    // Open the output file
    file = fopen("output.txt", "w");
    if (file == NULL) {
        printf("Error opening output file\n");
        exit(1);
    }

    // Write the word count to the output file
    fprintf(file, "Word Count:\n");
    for (i = 0; i < word_count; i++) {
        fprintf(file, "%s: %d\n", words[i].word, words[i].count);
    }

    // Close the output file
    fclose(file);

    return 0;
}