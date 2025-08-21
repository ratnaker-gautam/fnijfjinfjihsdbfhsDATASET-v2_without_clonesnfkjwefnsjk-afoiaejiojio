//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 100000
#define UNKNOWN_WORD -1

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void initialize(WordFrequency *word_frequency) {
    for (int i = 0; i < MAX_WORDS; i++) {
        word_frequency[i].frequency = 0;
        strcpy(word_frequency[i].word, "");
    }
}

int compare(const void *a, const void *b) {
    WordFrequency *word_a = (WordFrequency *)a;
    WordFrequency *word_b = (WordFrequency *)b;

    if (word_a->frequency > word_b->frequency) {
        return -1;
    } else if (word_a->frequency < word_b->frequency) {
        return 1;
    } else {
        return 0;
    }
}

void update_frequency(WordFrequency *word_frequency, char *word) {
    int index = hash(word);

    if (word_frequency[index].frequency == 0) {
        strcpy(word_frequency[index].word, word);
        word_frequency[index].frequency = 1;
    } else if (strcmp(word_frequency[index].word, word) == 0) {
        word_frequency[index].frequency++;
    }
}

int hash(char *word) {
    int hash_value = 0;

    for (int i = 0; i < strlen(word); i++) {
        hash_value += tolower(word[i]) - 'a';
    }

    return hash_value % MAX_WORDS;
}

void print_word_frequencies(WordFrequency *word_frequency) {
    qsort(word_frequency, MAX_WORDS, sizeof(WordFrequency), compare);

    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_frequency[i].frequency > 0) {
            printf("%s: %d\n", word_frequency[i].word, word_frequency[i].frequency);
        }
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency word_frequency[MAX_WORDS];

    initialize(word_frequency);

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *token = strtok(line, ",.!?;:\"'");

        while (token!= NULL) {
            int word_length = strlen(token);

            if (word_length > 0 && word_length <= MAX_WORD_LENGTH) {
                strcpy(word, token);
                update_frequency(word_frequency, word);
            }

            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);

    print_word_frequencies(word_frequency);

    return 0;
}