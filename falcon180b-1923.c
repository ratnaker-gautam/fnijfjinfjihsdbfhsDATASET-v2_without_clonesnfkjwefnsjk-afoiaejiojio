//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: surprised
/* C Ebook reader example program */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[1000];
    char *word;
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    /* Open the ebook file */
    file = fopen("ebook.txt", "r");
    if (file == NULL) {
        printf("Error opening ebook file.\n");
        exit(1);
    }

    /* Read each line of the ebook file */
    while (fgets(line, sizeof(line), file)!= NULL) {
        /* Convert all characters to lowercase */
        for (i = 0; line[i]!= '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        /* Tokenize the line into individual words */
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            /* Check if the word is already in the list */
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    /* If found, increment the count */
                    words[i].count++;
                    break;
                }
            }

            /* If not found, add the word to the list */
            if (i == numWords) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    /* Close the ebook file */
    fclose(file);

    /* Print the word count list */
    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}