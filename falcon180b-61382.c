//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    char filename[MAX_WORD_LENGTH];
    printf("Enter filename: ");
    scanf("%s", filename);

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char word[MAX_WORD_LENGTH];
    int num_words = 0;
    WordCount words[MAX_NUM_WORDS];
    memset(words, 0, sizeof(WordCount) * MAX_NUM_WORDS);

    while (fscanf(file, "%s", word)!= EOF) {
        num_words++;
        if (num_words >= MAX_NUM_WORDS) {
            printf("Too many words in file.\n");
            fclose(file);
            return 1;
        }

        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }

        if (i == num_words) {
            strcpy(words[num_words].word, word);
            words[num_words].count = 1;
            num_words++;
        }
    }

    fclose(file);

    printf("Enter search word: ");
    scanf("%s", word);

    int total_count = 0;
    for (int i = 0; i < num_words; i++) {
        if (strcmp(word, words[i].word) == 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
            total_count += words[i].count;
        }
    }

    if (total_count == 0) {
        printf("Word not found.\n");
    }

    return 0;
}