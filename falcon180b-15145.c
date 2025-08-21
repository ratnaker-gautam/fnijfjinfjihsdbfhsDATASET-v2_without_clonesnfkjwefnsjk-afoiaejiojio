//Falcon-180B DATASET v1.0 Category: Binary search trees ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <limits.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int numWords;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *) a;
    WordCount *wc2 = (WordCount *) b;
    return strcmp(wc1->word, wc2->word);
}

void printWordFrequency(WordFrequency *wf) {
    int i;
    printf("Word\tFrequency\n");
    for (i = 0; i < wf->numWords; i++) {
        printf("%s\t%d\n", wf->words[i].word, wf->words[i].count);
    }
}

int main() {
    FILE *file;
    char ch;
    char word[MAX_WORD_LENGTH];
    WordFrequency wf;
    WordCount *found = NULL;
    int wordCount = 0;
    int i;

    // Initialize word frequency to zero
    for (i = 0; i < MAX_WORDS; i++) {
        wf.words[i].count = 0;
    }
    wf.numWords = 0;

    // Open input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file\n");
        return 1;
    }

    // Read input file and count word frequency
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word[0] = toupper(ch);
            word[1] = '\0';
            while ((ch = fgetc(file))!= EOF && isalnum(ch)) {
                strcat(word, &ch);
            }
            found = bsearch(&word[0], wf.words, wf.numWords, sizeof(WordCount), compareWords);
            if (found == NULL) {
                if (wf.numWords >= MAX_WORDS) {
                    printf("Maximum number of words reached\n");
                    break;
                }
                strcpy(found->word, word);
                found->count = 1;
                wf.numWords++;
            } else {
                found->count++;
            }
            wordCount++;
        }
    }

    // Sort word frequency in descending order
    qsort(wf.words, wf.numWords, sizeof(WordCount), compareWords);

    // Print word frequency
    printWordFrequency(&wf);

    // Close input file
    fclose(file);

    return 0;
}