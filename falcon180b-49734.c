//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

char words[MAX_WORDS][MAX_WORD_LENGTH];
int num_words;

void read_words(char *filename) {
    FILE *fp;
    char line[1000];
    char *word;
    int i = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    while (fgets(line, 1000, fp)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Error: too many words\n");
                exit(1);
            }
            strcpy(words[i], word);
            i++;
            word = strtok(NULL, ",.?!;:");
        }
    }

    num_words = i;
    fclose(fp);
}

void print_words() {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
}

void reverse_words() {
    char temp[MAX_WORD_LENGTH];
    int i, j;

    for (i = 0, j = num_words - 1; i < j; i++, j--) {
        strcpy(temp, words[i]);
        strcpy(words[i], words[j]);
        strcpy(words[j], temp);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Error: no filename specified\n");
        exit(1);
    }

    read_words(argv[1]);
    reverse_words();
    print_words();

    return 0;
}