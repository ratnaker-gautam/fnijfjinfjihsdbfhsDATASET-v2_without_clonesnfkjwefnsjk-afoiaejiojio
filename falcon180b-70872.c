//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: introspective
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

int compare(const void *a, const void *b) {
    WordCount *word1 = (WordCount *)a;
    WordCount *word2 = (WordCount *)b;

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
    char line[1000];
    char *token;
    WordCount words[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    // Read file and count words
    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, ",.!?;:\"'");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Too many words in input file.\n");
                exit(1);
            }

            int word_length = strlen(token);
            if (word_length > MAX_WORD_LENGTH) {
                printf("Error: Word is too long: \"%s\"\n", token);
                exit(1);
            }

            strcpy(words[num_words].word, token);
            words[num_words].count = 1;
            num_words++;

            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);

    // Sort words by frequency
    qsort(words, num_words, sizeof(WordCount), compare);

    // Print word count
    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}