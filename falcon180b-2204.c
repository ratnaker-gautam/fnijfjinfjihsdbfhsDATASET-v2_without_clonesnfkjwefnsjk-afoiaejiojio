//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: irregular
/* C Word Frequency Counter - Irregular Style */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compare(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency *)a;
    WordFrequency *word2 = (WordFrequency *)b;
    return strcmp(word1->word, word2->word);
}

void print_word_frequency(WordFrequency *word_frequency, int num_words) {
    qsort(word_frequency, num_words, sizeof(WordFrequency), compare);
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_frequency[i].word, word_frequency[i].count);
    }
}

int main() {
    FILE *fp;
    char ch;
    int word_count = 0;
    WordFrequency word_frequency[MAX_WORDS];

    /* Open the file */
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    /* Read the file and count the frequency of each word */
    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            char word[MAX_WORD_LENGTH];
            int word_length = 0;
            while (isalpha(ch)) {
                word[word_length++] = tolower(ch);
                ch = fgetc(fp);
            }
            word[word_length] = '\0';

            /* Check if the word is already in the array */
            int found = 0;
            for (int i = 0; i < word_count; i++) {
                if (strcmp(word_frequency[i].word, word) == 0) {
                    word_frequency[i].count++;
                    found = 1;
                    break;
                }
            }

            /* Add the word to the array if it's not already there */
            if (!found) {
                strcpy(word_frequency[word_count].word, word);
                word_frequency[word_count].count = 1;
                word_count++;
            }
        }
    }

    /* Close the file */
    fclose(fp);

    /* Sort the words by frequency */
    qsort(word_frequency, word_count, sizeof(WordFrequency), compare);

    /* Print the word frequency */
    printf("Word frequency:\n");
    print_word_frequency(word_frequency, word_count);

    return 0;
}