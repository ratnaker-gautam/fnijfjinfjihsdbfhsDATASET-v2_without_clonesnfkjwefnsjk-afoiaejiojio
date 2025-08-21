//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void initialize_word_frequency(WordFrequency *frequency) {
    frequency->count = 0;
    memset(frequency->word, '\0', MAX_WORD_LENGTH);
}

int compare_words(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency *)a;
    WordFrequency *word2 = (WordFrequency *)b;
    return strcmp(word1->word, word2->word);
}

void update_word_frequency(WordFrequency *frequency, const char *word) {
    strcpy(frequency->word, word);
    frequency->count++;
}

void sort_word_frequency(WordFrequency *frequency, int num_words) {
    qsort(frequency, num_words, sizeof(WordFrequency), compare_words);
}

int main() {
    FILE *input_file;
    char input_buffer[1024];
    char *word;
    char *delimiters = " \t\n\r\f\v.?!;:\"'()[]{}<>";
    WordFrequency frequencies[MAX_WORDS];
    int num_words = 0;
    int i;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    initialize_word_frequency(frequencies);

    while (fgets(input_buffer, 1024, input_file)!= NULL) {
        word = strtok(input_buffer, delimiters);
        while (word!= NULL) {
            update_word_frequency(&frequencies[num_words], word);
            num_words++;
            if (num_words >= MAX_WORDS) {
                break;
            }
            word = strtok(NULL, delimiters);
        }
    }

    fclose(input_file);

    sort_word_frequency(frequencies, num_words);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].count);
    }

    return 0;
}