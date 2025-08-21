//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[100];
    char word[MAX_WORD_LEN];
    int i, j;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    // Open input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    // Read in each line of the file and count words
    while (fgets(line, 100, file)!= NULL) {
        i = 0;
        while (line[i]!= '\0') {
            if (isalpha(line[i])) {
                j = 0;
                while (isalpha(line[i]) && j < MAX_WORD_LEN) {
                    word[j++] = tolower(line[i++]);
                }
                word[j] = '\0';
                for (int k = 0; k < numWords; k++) {
                    if (strcmp(words[k].word, word) == 0) {
                        words[k].count++;
                        break;
                    }
                }
                if (numWords < MAX_WORDS) {
                    strcpy(words[numWords].word, word);
                    words[numWords].count = 1;
                    numWords++;
                }
            }
            i++;
        }
    }

    // Print out the word count for each word
    for (int k = 0; k < numWords; k++) {
        printf("%s: %d\n", words[k].word, words[k].count);
    }

    // Close input file
    fclose(file);

    return 0;
}