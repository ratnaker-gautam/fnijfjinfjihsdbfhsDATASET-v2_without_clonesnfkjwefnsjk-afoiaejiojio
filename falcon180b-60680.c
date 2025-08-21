//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: peaceful
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_NUM_WORDS 1000

struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *inputFile;
    char line[MAX_LINE_LENGTH];
    int numWords = 0;
    struct Word words[MAX_NUM_WORDS];
    int i, j;

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Read words from input file
    while (fgets(line, MAX_LINE_LENGTH, inputFile)!= NULL) {
        i = 0;
        j = 0;
        while (line[j]!= '\0') {
            if (isalnum(line[j])) {
                if (i < MAX_WORD_LENGTH) {
                    words[numWords].word[i] = line[j];
                    i++;
                }
            }
            j++;
        }
        words[numWords].word[i] = '\0';
        words[numWords].count = 1;
        numWords++;
    }

    // Sort words alphabetically
    for (i = 0; i < numWords - 1; i++) {
        for (j = i + 1; j < numWords; j++) {
            if (strcmp(words[i].word, words[j].word) > 0) {
                struct Word temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print word frequency
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close input file
    fclose(inputFile);

    return 0;
}