//Falcon2-11B DATASET v1.0 Category: File handling ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main(int argc, char **argv) {
    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }
    
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }
    
    WordFrequency words[MAX_WORDS];
    int num_words = 0;
    
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word) == 1) {
        if (strlen(word) >= MAX_WORD_LENGTH) {
            continue; // Skip words longer than MAX_WORD_LENGTH
        }
        
        if (num_words >= MAX_WORDS) {
            printf("Too many words in file\n");
            return 1;
        }
        
        memset(words + num_words, 0, sizeof(WordFrequency));
        strcpy(words[num_words].word, word);
        words[num_words].count = 1;
        num_words++;
    }
    
    fclose(file);
    
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
    
    return 0;
}