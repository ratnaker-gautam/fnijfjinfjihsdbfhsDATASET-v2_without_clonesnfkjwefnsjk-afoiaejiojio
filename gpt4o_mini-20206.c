//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void to_lower_case(char *str) {
    for(int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

bool word_exists(Word words[], int size, const char *word) {
    for(int i = 0; i < size; i++) {
        if(strcmp(words[i].word, word) == 0) {
            return true;
        }
    }
    return false;
}

void add_word(Word words[], int *size, const char *word) {
    for(int i = 0; i < *size; i++) {
        if(strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    strcpy(words[*size].word, word);
    words[*size].count = 1;
    (*size)++;
}

void print_word_frequencies(Word words[], int size) {
    printf("\nWord Frequency Count:\n");
    printf("---------------------------------\n");
    for(int i = 0; i < size; i++) {
        printf("%-15s : %d\n", words[i].word, words[i].count);
    }
}

void sort_words(Word words[], int size) {
    for(int i = 0; i < size - 1; i++) {
        for(int j = 0; j < size - i - 1; j++) {
            if(words[j].count < words[j + 1].count) {
                Word temp = words[j];
                words[j] = words[j + 1];
                words[j + 1] = temp;
            }
        }
    }
}

void clean_and_count_words(char *filename) {
    FILE *file = fopen(filename, "r");
    if(file == NULL) {
        printf("Could not open file %s. Please check the file name and path.\n", filename);
        return;
    }

    Word words[MAX_WORDS];
    int size = 0;
    char word[MAX_WORD_LENGTH];
    while(fscanf(file, " %99s", word) == 1) {
        to_lower_case(word);
        add_word(words, &size, word);
    }

    fclose(file);
    
    sort_words(words, size);
    print_word_frequencies(words, size);
}

void display_usage() {
    printf("Usage: word_frequency_counter <filename>\n");
    printf("Example: word_frequency_counter text.txt\n");
}

int main(int argc, char *argv[]) {
    if(argc != 2) {
        display_usage();
        return EXIT_FAILURE;
    }

    clean_and_count_words(argv[1]);

    return EXIT_SUCCESS;
}