//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32
#define MAX_WORDS 1000

typedef struct {
    char* word;
    int frequency;
} WordFrequency;

int compare_word_frequency(const void* a, const void* b) {
    const WordFrequency* word_frequency_a = a;
    const WordFrequency* word_frequency_b = b;

    if (word_frequency_a->frequency > word_frequency_b->frequency) {
        return -1;
    } else if (word_frequency_a->frequency < word_frequency_b->frequency) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE* input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency word_frequency_table[MAX_WORDS];
    memset(word_frequency_table, 0, sizeof(word_frequency_table));

    int num_words = 0;
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char* token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (strlen(token) <= MAX_WORD_LENGTH) {
                if (num_words >= MAX_WORDS) {
                    printf("Error: Maximum number of words exceeded.\n");
                    fclose(input_file);
                    return 1;
                }

                strcpy(word_frequency_table[num_words].word, token);
                word_frequency_table[num_words].frequency++;
                num_words++;
            }

            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(input_file);

    qsort(word_frequency_table, num_words, sizeof(WordFrequency), compare_word_frequency);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_frequency_table[i].word, word_frequency_table[i].frequency);
    }

    return 0;
}