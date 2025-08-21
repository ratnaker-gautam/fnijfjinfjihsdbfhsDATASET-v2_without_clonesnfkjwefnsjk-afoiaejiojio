//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000000
#define WORD_LENGTH 100

typedef struct {
    char word[WORD_LENGTH];
    int frequency;
} WordFrequency;

void initialize_word_frequency(WordFrequency* word_frequency) {
    strcpy(word_frequency->word, "");
    word_frequency->frequency = 0;
}

int compare_words(const void* word1, const void* word2) {
    return strcmp(*(char**)word1, *(char**)word2);
}

void update_word_frequency(WordFrequency* word_frequency, const char* word) {
    if (strcmp(word_frequency->word, word) == 0) {
        word_frequency->frequency++;
    } else {
        strcpy(word_frequency->word, word);
        word_frequency->frequency = 1;
    }
}

void print_word_frequency(const WordFrequency* word_frequency) {
    printf("%s: %d\n", word_frequency->word, word_frequency->frequency);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    WordFrequency* word_frequency_table = malloc(sizeof(WordFrequency) * MAX_WORDS);
    if (word_frequency_table == NULL) {
        printf("Error allocating memory.\n");
        fclose(file);
        return 1;
    }

    for (int i = 0; i < MAX_WORDS; i++) {
        initialize_word_frequency(&word_frequency_table[i]);
    }

    char buffer[WORD_LENGTH];
    while (fscanf(file, "%s", buffer)!= EOF) {
        update_word_frequency(&word_frequency_table[hash(buffer) % MAX_WORDS], buffer);
    }

    fclose(file);

    qsort(word_frequency_table, MAX_WORDS, sizeof(WordFrequency), compare_words);

    for (int i = 0; i < MAX_WORDS; i++) {
        print_word_frequency(&word_frequency_table[i]);
    }

    free(word_frequency_table);

    return 0;
}

int hash(const char* str) {
    int hash = 0;
    for (int i = 0; i < strlen(str); i++) {
        hash = (hash * 31 + str[i]) % MAX_WORDS;
    }
    return hash;
}