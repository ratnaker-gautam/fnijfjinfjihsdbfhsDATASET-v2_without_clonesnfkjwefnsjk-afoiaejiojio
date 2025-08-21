//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_SIZE 50

typedef struct word_count_t {
    char word[WORD_SIZE];
    int count;
} WordCount;

void count_words(char* text, WordCount* words) {
    char* word = strtok(text, ",.?!;:");
    while(word!= NULL) {
        word[strcspn(word, ",.?!;:")] = '\0';
        int i;
        for(i = 0; i < MAX_WORDS; i++) {
            if(strcmp(words[i].word, word) == 0) {
                words[i].count++;
                break;
            }
        }
        if(i == MAX_WORDS) {
            strncpy(words[i].word, word, WORD_SIZE);
            words[i].count = 1;
            i++;
            if(i == MAX_WORDS) {
                printf("Too many unique words. ");
                exit(1);
            }
        }
        word = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(WordCount* words) {
    printf("Word Count:\n");
    for(int i = 0; i < MAX_WORDS; i++) {
        if(words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char** argv) {
    if(argc < 2) {
        printf("Usage: %s <text_file>\n", argv[0]);
        exit(1);
    }

    FILE* file = fopen(argv[1], "r");
    if(file == NULL) {
        printf("Could not open file. ");
        exit(1);
    }

    char text[1000000];
    fread(text, sizeof(char), 1000000, file);
    fclose(file);

    WordCount words[MAX_WORDS];
    memset(words, 0, sizeof(WordCount) * MAX_WORDS);

    count_words(text, words);
    print_word_counts(words);

    return 0;
}