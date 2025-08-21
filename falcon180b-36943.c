//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compare_words(const void *a, const void *b) {
    Word *word1 = (Word *) a;
    Word *word2 = (Word *) b;

    if (word1->count > word2->count) {
        return -1;
    } else if (word1->count < word2->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *file;
    char line[512];
    char *word;
    Word words[MAX_WORDS];
    int num_words = 0;

    file = fopen("logfile.txt", "r");

    if (file == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    while (fgets(line, 512, file)!= NULL) {
        word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Maximum number of words exceeded.\n");
                exit(1);
            }

            strcpy(words[num_words].word, word);
            words[num_words].count = 1;
            num_words++;

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    qsort(words, num_words, sizeof(Word), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}