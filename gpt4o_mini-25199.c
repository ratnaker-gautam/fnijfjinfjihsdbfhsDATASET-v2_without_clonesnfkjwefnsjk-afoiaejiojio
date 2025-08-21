//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct Word {
    char text[MAX_WORD_LENGTH];
    int count;
} Word;

void initialize_words(Word *words, int *size) {
    *size = 0;
}

int find_word(Word *words, int size, const char *word) {
    for (int i = 0; i < size; i++) {
        if (strcmp(words[i].text, word) == 0) {
            return i;
        }
    }
    return -1;
}

void add_word(Word *words, int *size, const char *word) {
    int index = find_word(words, *size, word);
    if (index != -1) {
        words[index].count++;
    } else {
        if (*size < MAX_WORDS) {
            strcpy(words[*size].text, word);
            words[*size].count = 1;
            (*size)++;
        } else {
            fprintf(stderr, "Maximum word limit reached\n");
        }
    }
}

void count_words_in_line(Word *words, int *size, const char *line) {
    char *token;
    char line_copy[MAX_LINE_LENGTH];
    strcpy(line_copy, line);
    
    token = strtok(line_copy, " \t\r\n");
    while (token != NULL) {
        char *clean_word = token;

        // Convert word to lowercase for consistency
        for (int i = 0; clean_word[i]; i++) {
            clean_word[i] = tolower(clean_word[i]);
        }
        
        add_word(words, size, clean_word);
        
        token = strtok(NULL, " \t\r\n");
    }
}

void print_word_count(const Word *words, int size) {
    printf("Word Frequency Count:\n");
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", words[i].text, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    Word words[MAX_WORDS];
    int size;
    initialize_words(words, &size);
    
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        count_words_in_line(words, &size, line);
    }
    
    fclose(file);
    print_word_count(words, size);
    
    return 0;
}