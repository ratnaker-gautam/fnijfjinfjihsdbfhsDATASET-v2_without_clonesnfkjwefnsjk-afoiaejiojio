//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000000

typedef struct {
    char word[MAX_WORD_LENGTH+1];
    int frequency;
} WordFrequency;

bool compare_word_frequency(const void *a, const void *b) {
    const WordFrequency *word_a = (const WordFrequency *)a;
    const WordFrequency *word_b = (const WordFrequency *)b;
    return (word_a->frequency > word_b->frequency);
}

int main() {
    FILE *file;
    char ch, word[MAX_WORD_LENGTH+1];
    int word_count = 0;
    WordFrequency word_frequency[MAX_WORDS];
    memset(word_frequency, 0, sizeof(word_frequency));

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Input file not found.\n");
        return 1;
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word[0] = tolower(ch);
            int word_length = 1;
            while ((ch = fgetc(file))!= EOF && isalnum(ch)) {
                if (word_length >= MAX_WORD_LENGTH) {
                    break;
                }
                word[word_length++] = tolower(ch);
            }
            word[word_length] = '\0';

            for (int i = 0; i < word_count; i++) {
                if (strcmp(word, word_frequency[i].word) == 0) {
                    word_frequency[i].frequency++;
                    break;
                }
            }

            if (word_count >= MAX_WORDS) {
                break;
            }

            strcpy(word_frequency[word_count].word, word);
            word_frequency[word_count].frequency = 1;
            word_count++;
        }
    }

    fclose(file);

    qsort(word_frequency, word_count, sizeof(WordFrequency), compare_word_frequency);

    printf("Word\tFrequency\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s\t%d\n", word_frequency[i].word, word_frequency[i].frequency);
    }

    return 0;
}