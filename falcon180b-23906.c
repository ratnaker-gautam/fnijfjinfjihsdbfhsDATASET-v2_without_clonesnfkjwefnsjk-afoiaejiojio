//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void process_line(char* line, WordFrequency* word_frequencies) {
    char* word = strtok(line, ",.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }
        WordFrequency* frequency = NULL;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(word, word_frequencies[i].word) == 0) {
                frequency = &word_frequencies[i];
                break;
            }
        }
        if (frequency == NULL) {
            if (word_frequencies->count >= MAX_WORDS) {
                fprintf(stderr, "Too many words! ");
                exit(1);
            }
            strcpy(frequency->word, word);
            frequency->count = 1;
            word_frequencies->count++;
        } else {
            frequency->count++;
        }
        word = strtok(NULL, ",.?!;:");
    }
}

int main() {
    FILE* file;
    char line[1024];
    WordFrequency word_frequencies[MAX_WORDS];
    memset(word_frequencies, 0, sizeof(word_frequencies));
    file = fopen("input.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening input file! ");
        exit(1);
    }
    int line_number = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        line_number++;
        process_line(line, word_frequencies);
    }
    fclose(file);
    printf("Line %d has the highest frequency of words.\n", line_number);
    return 0;
}