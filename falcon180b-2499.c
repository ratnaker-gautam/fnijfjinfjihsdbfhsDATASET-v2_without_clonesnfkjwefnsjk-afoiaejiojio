//Falcon-180B DATASET v1.0 Category: Text processing ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void read_file(FILE *file, char *line, int max_length) {
    int length = 0;
    while ((length < max_length - 1) && (fscanf(file, "%s", line + length)!= EOF)) {
        length++;
    }
    line[length] = '\0';
}

int compare_words(const void *a, const void *b) {
    const WordFrequency *word_a = (const WordFrequency *)a;
    const WordFrequency *word_b = (const WordFrequency *)b;
    return strcmp(word_a->word, word_b->word);
}

void print_word_frequencies(WordFrequency *word_frequencies, int num_words) {
    qsort(word_frequencies, num_words, sizeof(WordFrequency), compare_words);
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].count);
    }
}

int main() {
    FILE *input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    int num_words = 0;
    WordFrequency word_frequencies[MAX_WORDS];

    while (fgets(line, MAX_WORD_LENGTH, input_file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }
            int word_length = strlen(token);
            if (word_length >= MAX_WORD_LENGTH) {
                printf("Word too long: %s\n", token);
                continue;
            }
            strcpy(word_frequencies[num_words].word, token);
            word_frequencies[num_words].count = 1;
            num_words++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    if (num_words == 0) {
        printf("No words found in input file.\n");
        return 1;
    }

    print_word_frequencies(word_frequencies, num_words);

    return 0;
}