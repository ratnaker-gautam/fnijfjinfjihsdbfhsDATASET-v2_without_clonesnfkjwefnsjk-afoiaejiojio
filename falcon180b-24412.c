//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compare_words(const void *a, const void *b) {
    Word *word1 = (Word *)a;
    Word *word2 = (Word *)b;
    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *file;
    char word[MAX_WORD_LENGTH];
    char line[1000];
    Word words[MAX_WORDS];
    int num_words = 0;
    int i, j;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read in words from input file
    while (fgets(line, sizeof(line), file)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                word[0] = tolower(line[i]);
                for (j = 1; j < strlen(line) && isalpha(line[i+j]); j++) {
                    strncat(word, &line[i+j], 1);
                }
                word[j] = '\0';
                if (num_words == MAX_WORDS) {
                    printf("Error: Maximum number of words exceeded.\n");
                    exit(1);
                }
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
        }
    }

    // Sort words alphabetically
    qsort(words, num_words, sizeof(Word), compare_words);

    // Print out misspelled words
    printf("Misspelled words:\n");
    for (i = 0; i < num_words; i++) {
        if (words[i].count > 1) {
            printf("%s: %d occurrences\n", words[i].word, words[i].count);
        }
    }

    fclose(file);
    return 0;
}