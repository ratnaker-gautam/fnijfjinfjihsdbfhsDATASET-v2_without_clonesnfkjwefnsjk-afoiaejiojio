//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

char words[MAX_WORDS][MAX_WORD_LENGTH];
int num_words = 0;

void read_words_file(char *filename) {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    char *word;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            strcpy(words[num_words], word);
            num_words++;
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words in file\n");
                exit(1);
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);
}

void generate_conspiracy_theory(int num_sentences) {
    int i, j;
    char theory[MAX_WORD_LENGTH * num_sentences];
    theory[0] = '\0';

    srand(time(NULL));
    for (i = 0; i < num_sentences; i++) {
        j = rand() % num_words;
        strcat(theory, words[j]);
        strcat(theory, " ");
    }

    printf("Conspiracy theory: %s\n", theory);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    read_words_file(argv[1]);
    generate_conspiracy_theory(10);

    return 0;
}