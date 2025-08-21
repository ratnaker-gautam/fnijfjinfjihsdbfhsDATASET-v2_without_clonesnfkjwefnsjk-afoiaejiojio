//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare_words(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;

    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *fp;
    char line[2048];
    char *word;
    WordCount words[1000];
    int num_words = 0;

    // Open the input file
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    // Read in the words and count their frequencies
    while (fgets(line, sizeof(line), fp)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            // Convert the word to lowercase and remove non-alphabetic characters
            char *p = word;
            while (*p!= '\0') {
                if (!isalpha(*p)) {
                    *p = '\0';
                }
                p++;
            }

            // Search for the word in the array of words
            WordCount *found = bsearch(word, words, num_words, sizeof(WordCount), compare_words);

            if (found == NULL) {
                // Word not found, add it to the array
                if (num_words >= 1000) {
                    printf("Error: too many words.\n");
                    exit(1);
                }
                strcpy(found->word, word);
                found->count = 1;
                num_words++;
            } else {
                // Word found, increment its count
                found->count++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    // Close the input file
    fclose(fp);

    // Print out the word frequencies
    qsort(words, num_words, sizeof(WordCount), compare_words);
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}