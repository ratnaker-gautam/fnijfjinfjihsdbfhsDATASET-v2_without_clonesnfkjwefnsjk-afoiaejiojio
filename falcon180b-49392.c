//Falcon-180B DATASET v1.0 Category: Data mining ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *w1 = (WordCount *)a;
    WordCount *w2 = (WordCount *)b;
    return strcmp(w1->word, w2->word);
}

int main() {
    FILE *file;
    char word[MAX_WORD_LENGTH];
    char line[1024];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open the file
    if ((file = fopen("input.txt", "r")) == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    // Read the file and count the words
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *p = line;
        while ((*p = toupper(*p))!= '\0') {
            if (isalpha(*p)) {
                if (numWords == MAX_WORDS) {
                    printf("Error: too many words.\n");
                    exit(1);
                }
                strcpy(words[numWords].word, p);
                words[numWords].count = 1;
                numWords++;
            }
            p++;
        }
    }

    // Sort the words alphabetically
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print the word count
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close the file
    fclose(file);

    return 0;
}