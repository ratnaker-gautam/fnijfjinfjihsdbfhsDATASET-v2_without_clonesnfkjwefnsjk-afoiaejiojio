//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[100];
    char word[MAX_WORD_LEN];
    Word wtable[MAX_WORDS];
    int num_words = 0;
    int i, j;

    // Initialize word table
    for (i = 0; i < MAX_WORDS; i++) {
        wtable[i].word[0] = '\0';
        wtable[i].count = 0;
    }

    // Open input file
    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    // Read input file
    while (fgets(line, 100, fp)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (strlen(token) <= MAX_WORD_LEN) {
                strcpy(word, token);
                for (j = 0; j < num_words; j++) {
                    if (strcmp(wtable[j].word, word) == 0) {
                        wtable[j].count++;
                        break;
                    }
                }
                if (j == num_words) {
                    strcpy(wtable[num_words].word, word);
                    wtable[num_words].count = 1;
                    num_words++;
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    // Print word table
    printf("Word\tCount\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", wtable[i].word, wtable[i].count);
    }

    // Close input file
    fclose(fp);

    return 0;
}