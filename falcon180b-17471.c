//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: relaxed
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

void read_words(FILE *fp, Word words[]) {
    char line[100];
    int i = 0;
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (i == MAX_WORDS) {
                printf("Error: Too many words!\n");
                exit(1);
            }
            strcpy(words[i].word, word);
            words[i].count = 0;
            i++;
            word = strtok(NULL, ",.?!;:");
        }
    }
}

void spell_check(FILE *fp, Word words[]) {
    char line[100];
    int i, j, k;
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            for (i = 0; i < MAX_WORDS; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == MAX_WORDS) {
                for (j = 0; j < MAX_WORDS; j++) {
                    if (strcmp(word, words[j].word) == 0) {
                        printf("Possible typo: %s -> %s\n", word, words[j].word);
                        break;
                    }
                }
                if (j == MAX_WORDS) {
                    printf("Unknown word: %s\n", word);
                }
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return 1;
    }
    FILE *dict_fp = fopen(argv[1], "r");
    if (dict_fp == NULL) {
        printf("Error: Cannot open dictionary file!\n");
        return 1;
    }
    Word words[MAX_WORDS];
    read_words(dict_fp, words);
    fclose(dict_fp);

    FILE *text_fp = fopen(argv[2], "r");
    if (text_fp == NULL) {
        printf("Error: Cannot open text file!\n");
        return 1;
    }
    spell_check(text_fp, words);
    fclose(text_fp);

    return 0;
}