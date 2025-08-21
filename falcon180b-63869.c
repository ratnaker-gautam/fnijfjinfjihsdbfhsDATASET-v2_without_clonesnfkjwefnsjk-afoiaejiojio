//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void process_line(char* line, WordFrequency* word_frequencies) {
    char* word = strtok(line, " ");
    while(word!= NULL) {
        int i;
        for(i = 0; i < MAX_WORDS; i++) {
            if(strcmp(word_frequencies[i].word, word) == 0) {
                word_frequencies[i].count++;
                break;
            }
        }
        if(i == MAX_WORDS) {
            if(word_frequencies[MAX_WORDS - 1].count == 0) {
                strcpy(word_frequencies[MAX_WORDS - 1].word, word);
                word_frequencies[MAX_WORDS - 1].count = 1;
            }
        }
        word = strtok(NULL, " ");
    }
}

int compare_frequencies(const void* a, const void* b) {
    WordFrequency* fa = (WordFrequency*)a;
    WordFrequency* fb = (WordFrequency*)b;
    if(fa->count > fb->count) {
        return -1;
    } else if(fa->count < fb->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE* input_file;
    char line[1000];
    WordFrequency word_frequencies[MAX_WORDS];
    int i, j;

    input_file = fopen("input.txt", "r");

    if(input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    for(i = 0; i < MAX_WORDS; i++) {
        word_frequencies[i].word[0] = '\0';
        word_frequencies[i].count = 0;
    }

    while(fgets(line, sizeof(line), input_file)!= NULL) {
        process_line(line, word_frequencies);
    }

    fclose(input_file);

    qsort(word_frequencies, MAX_WORDS, sizeof(WordFrequency), compare_frequencies);

    for(i = 0; i < MAX_WORDS; i++) {
        if(word_frequencies[i].count > 0) {
            printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].count);
        }
    }

    return 0;
}