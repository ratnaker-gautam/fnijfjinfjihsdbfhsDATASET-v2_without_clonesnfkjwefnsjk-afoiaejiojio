//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int i, j;
    WordCount words[MAX_WORDS];

    // Initialize all word counts to zero
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    // Open input file
    if ((file = fopen("input.txt", "r")) == NULL) {
        printf("Error: Unable to open input file.\n");
        return 1;
    }

    // Read input file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        i = 0;
        j = 0;

        // Convert line to lowercase
        while (line[j]!= '\0') {
            if (isalpha(line[j])) {
                word[i++] = tolower(line[j]);
            }
            j++;
        }

        // Update word counts
        word[i] = '\0';
        for (j = 0; j < MAX_WORDS; j++) {
            if (strcmp(word, words[j].word) == 0) {
                words[j].count++;
                break;
            }
        }
    }

    // Close input file
    fclose(file);

    // Print word counts
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}