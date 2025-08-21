//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lowercase(char *str) {
    for(int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int compare(const void *a, const void *b) {
    return ((WordCount*)b)->count - ((WordCount*)a)->count;
}

void summarize_text(FILE *file) {
    WordCount word_counts[MAX_WORDS] = {0};
    int word_count_index = 0;
    char buffer[MAX_WORD_LENGTH];
    
    while(fscanf(file, " %99s", buffer) == 1) {
        to_lowercase(buffer);
        
        // Check if the word already exists in the word_counts
        int found = 0;
        for(int i = 0; i < word_count_index; i++) {
            if(strcmp(word_counts[i].word, buffer) == 0) {
                word_counts[i].count++;
                found = 1;
                break;
            }
        }
        
        // If not found, add a new word
        if(!found && word_count_index < MAX_WORDS) {
            strcpy(word_counts[word_count_index].word, buffer);
            word_counts[word_count_index].count = 1;
            word_count_index++;
        }
    }

    // Sort the words by frequency
    qsort(word_counts, word_count_index, sizeof(WordCount), compare);

    // Print the top 10 most frequent words
    printf("Top 10 most common words:\n");
    for(int i = 0; i < 10 && i < word_count_index; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        printf("Could not open file %s\n", argv[1]);
        return 1;
    }

    summarize_text(file);
    fclose(file);
    return 0;
}