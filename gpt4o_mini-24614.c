//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFrequency;

void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int compare(const void *a, const void *b) {
    return ((WordFrequency *)b)->count - ((WordFrequency *)a)->count; // Sort in descending order
}

void print_frequencies(WordFrequency *words, int word_count) {
    printf("Word Frequencies:\n");
    printf("------------------\n");
    for (int i = 0; i < word_count; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    WordFrequency words[MAX_WORDS] = {0};
    char word[MAX_WORD_LEN];
    int word_count = 0;
    FILE *file;
    
    const char *filename = "text.txt"; // Your input file here
    
    file = fopen(filename, "r");
    
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return 1;
    }

    while (fscanf(file, "%99s", word) == 1) {
        to_lower_case(word);
        
        int found = 0;
        for (int i = 0; i < word_count; i++) {
            if (strcmp(words[i].word, word) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }
        
        if (!found && word_count < MAX_WORDS) {
            strcpy(words[word_count].word, word);
            words[word_count].count = 1;
            word_count++;
        }
    }

    fclose(file);
    
    qsort(words, word_count, sizeof(WordFrequency), compare);
    
    print_frequencies(words, word_count);
    
    return 0;
}