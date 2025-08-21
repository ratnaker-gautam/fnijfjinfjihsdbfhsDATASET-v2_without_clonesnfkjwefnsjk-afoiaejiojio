//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void read_file(FILE* fp, Word* words) {
    char line[MAX_WORD_LENGTH];
    char* word;
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (strlen(word) > 0) {
                if (isalpha(word[0])) {
                    strcpy(words[hash(word)].word, word);
                    words[hash(word)].count++;
                }
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
}

int hash(char* word) {
    int sum = 0;
    while (*word) {
        sum += *word;
        word++;
    }
    return sum % MAX_WORDS;
}

void print_misspelled_words(Word* words) {
    printf("Misspelled words:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 1) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    FILE* fp;
    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }
    Word words[MAX_WORDS];
    read_file(fp, words);
    fclose(fp);
    print_misspelled_words(words);
    return 0;
}