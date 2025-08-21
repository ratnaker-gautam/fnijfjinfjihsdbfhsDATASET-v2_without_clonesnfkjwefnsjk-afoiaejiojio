//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

char word[MAX_WORD_LENGTH];

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    WordFrequency word_frequency[MAX_WORDS];
    int num_words = 0;
    int i;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word_start = line;
        char *word_end;
        int word_length;

        while ((word_end = strpbrk(word_start, ",.?!;:\"'"))!= NULL) {
            word_length = word_end - word_start;
            if (word_length > 0) {
                strncpy(word, word_start, word_length);
                word[word_length] = '\0';
                for (i = 0; i < num_words; i++) {
                    if (strcmp(word_frequency[i].word, word) == 0) {
                        word_frequency[i].count++;
                        break;
                    }
                }
                if (i == num_words) {
                    strcpy(word_frequency[num_words].word, word);
                    word_frequency[num_words].count = 1;
                    num_words++;
                }
                word_start = word_end + 1;
            }
        }
    }

    fclose(file);

    printf("Word\tFrequency\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_frequency[i].word, word_frequency[i].count);
    }

    return 0;
}